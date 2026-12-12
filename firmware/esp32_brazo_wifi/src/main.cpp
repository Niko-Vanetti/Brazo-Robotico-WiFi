#include <Arduino.h>
#include <Wire.h>
#include <WiFi.h>
#include <ESPmDNS.h>
#include <AsyncTCP.h>
#include <ESPAsyncWebServer.h>
#include <ArduinoJson.h>
#include <Adafruit_PWMServoDriver.h>

// ================= CONFIGURACIÓN WIFI =================
const char* WIFI_STA_SSID = "TU_WIFI_SSID";
const char* WIFI_STA_PASS = "TU_WIFI_PASS";
const char* WIFI_AP_SSID  = "Brazo-Robotico-WiFi";
const char* WIFI_AP_PASS  = "12345678";
const char* MDNS_HOST     = "brazo";

// ================= HARDWARE (PCA9685) =================
#ifndef PIN_I2C_SDA
#define PIN_I2C_SDA 21
#define PIN_I2C_SCL 22
#define PIN_PCA_OE  25
#define PIN_ESTOP   26
#endif

static constexpr int NUM_JOINTS = 7; // 6-DOF (J1..J6) + Pinza Retráctil (G = índice 6)
static constexpr uint8_t CH_J2_SLAVE = 7; // Segundo servo opuesto en Hombro J2 (2x DS3235SG = 70 kg*cm)
static constexpr float SERVO_FREQ_HZ = 50.0f;

struct JointConfig {
  uint8_t channel;
  float minAngle;
  float maxAngle;
  float rangeDeg;   // 270.0 para DS3225/DS3235SG, 180.0 para MG996R/MG90S
  float homeAngle;
  float parkAngle;
  float scanAngle;  // Pose elevada para escanear todo el tablero de ajedrez con la cámara
  uint16_t minUs;
  uint16_t maxUs;
};

static const JointConfig JOINTS[NUM_JOINTS] = {
  {0,   0.0f, 270.0f, 270.0f, 135.0f, 135.0f, 135.0f, 500, 2500}, // J1 Base Yaw (DS3225 270°)
  {1,  30.0f, 240.0f, 270.0f, 135.0f,  60.0f, 155.0f, 500, 2500}, // J2 Hombro Doble (2x DS3235SG 270° en CH1+CH7)
  {2,  20.0f, 250.0f, 270.0f, 135.0f, 210.0f, 115.0f, 500, 2500}, // J3 Codo Pitch (DS3235SG 270°)
  {3,   0.0f, 180.0f, 180.0f,  90.0f,  90.0f,  90.0f, 500, 2500}, // J4 Antebrazo Roll (MG996R)
  {4,  10.0f, 170.0f, 180.0f,  90.0f,  90.0f,  45.0f, 500, 2500}, // J5 Muñeca Pitch + Cámara (MG996R)
  {5,   0.0f, 180.0f, 180.0f,  90.0f,  90.0f,  90.0f, 500, 2500}, // J6 Brida Herramienta Roll (MG90S)
  {6,  20.0f, 120.0f, 180.0f,  45.0f,  30.0f,  25.0f, 500, 2500}  // G  Pinza Retráctil Ajedrez 14..42mm (MG90S)
};

Adafruit_PWMServoDriver pwm(0x40);
AsyncWebServer server(80);
AsyncWebSocket ws("/ws");

float currentAngles[NUM_JOINTS];
float targetAngles[NUM_JOINTS];
float maxSpeedDegPerSec = 60.0f;
bool estopActive = false;
uint32_t lastStepMs = 0;
uint32_t lastBroadcastMs = 0;

// Convierte ángulo a microsegundos y actualiza PCA9685 (sincroniza J2A + J2B espejo!)
void writeServoAngle(int idx, float deg) {
  const auto& j = JOINTS[idx];
  deg = constrain(deg, j.minAngle, j.maxAngle);
  float frac = deg / j.rangeDeg;
  uint16_t us = (uint16_t)(j.minUs + frac * (j.maxUs - j.minUs));
  pwm.writeMicroseconds(j.channel, us);
  if (idx == 1) {
    // Servo esclavo opuesto en J2: espejo exacto (rangeDeg - deg)
    float mirrorFrac = (j.rangeDeg - deg) / j.rangeDeg;
    uint16_t usMirror = (uint16_t)(j.minUs + mirrorFrac * (j.maxUs - j.minUs));
    pwm.writeMicroseconds(CH_J2_SLAVE, usMirror);
  }
}

void setEstop(bool active) {
  estopActive = active;
  // PCA9685 OE es activo en BAJO: HIGH = salidas deshabilitadas (seguro)
  digitalWrite(PIN_PCA_OE, estopActive ? HIGH : LOW);
  if (!estopActive) {
    for (int i = 0; i < NUM_JOINTS; i++) {
      targetAngles[i] = currentAngles[i];
      writeServoAngle(i, currentAngles[i]);
    }
  }
}

void setHome() {
  for (int i = 0; i < NUM_JOINTS; i++) targetAngles[i] = JOINTS[i].homeAngle;
}

void setPark() {
  for (int i = 0; i < NUM_JOINTS; i++) targetAngles[i] = JOINTS[i].parkAngle;
}

void setScan() {
  for (int i = 0; i < NUM_JOINTS; i++) targetAngles[i] = JOINTS[i].scanAngle;
}

String buildStatusJson() {
  JsonDocument doc;
  doc["type"] = "status";
  doc["estop"] = estopActive;
  doc["speed"] = maxSpeedDegPerSec;
  JsonArray a = doc["angles"].to<JsonArray>();
  JsonArray t = doc["targets"].to<JsonArray>();
  for (int i = 0; i < NUM_JOINTS; i++) {
    a.add(roundf(currentAngles[i] * 10.0f) / 10.0f);
    t.add(roundf(targetAngles[i] * 10.0f) / 10.0f);
  }
  String out;
  serializeJson(doc, out);
  return out;
}

void applyPoseFromJson(JsonDocument& doc) {
  if (doc["speed"].is<float>()) {
    maxSpeedDegPerSec = constrain(doc["speed"].as<float>(), 10.0f, 180.0f);
  }
  const char* keys[NUM_JOINTS] = {"j1", "j2", "j3", "j4", "j5", "j6", "g"};
  for (int i = 0; i < NUM_JOINTS; i++) {
    if (doc[keys[i]].is<float>()) {
      targetAngles[i] = constrain(doc[keys[i]].as<float>(), JOINTS[i].minAngle, JOINTS[i].maxAngle);
    }
  }
}

void handleJsonCommand(const String& body) {
  JsonDocument doc;
  if (deserializeJson(doc, body) != DeserializationError::Ok) return;
  const char* cmd = doc["cmd"] | "pose";

  if (strcmp(cmd, "estop") == 0) {
    setEstop(doc["active"] | true);
  } else if (strcmp(cmd, "home") == 0) {
    setHome();
  } else if (strcmp(cmd, "park") == 0) {
    setPark();
  } else if (strcmp(cmd, "scan") == 0) {
    setScan();
  } else if (strcmp(cmd, "joint") == 0) {
    int id = (doc["id"] | 0) - 1;
    if (id >= 0 && id < NUM_JOINTS && doc["angle"].is<float>()) {
      if (doc["speed"].is<float>()) maxSpeedDegPerSec = constrain(doc["speed"].as<float>(), 10.0f, 180.0f);
      targetAngles[id] = constrain(doc["angle"].as<float>(), JOINTS[id].minAngle, JOINTS[id].maxAngle);
    }
  } else {
    applyPoseFromJson(doc);
  }
  ws.textAll(buildStatusJson());
}

void onWsEvent(AsyncWebSocket* s, AsyncWebSocketClient* c, AwsEventType type, void* arg, uint8_t* data, size_t len) {
  if (type == WS_EVT_CONNECT) {
    c->text(buildStatusJson());
  } else if (type == WS_EVT_DATA) {
    AwsFrameInfo* info = (AwsFrameInfo*)arg;
    if (info->final && info->index == 0 && info->len == len && info->opcode == WS_TEXT) {
      String msg;
      msg.reserve(len + 1);
      for (size_t i = 0; i < len; i++) msg += (char)data[i];
      handleJsonCommand(msg);
    }
  }
}

void setupWiFi() {
  WiFi.mode(WIFI_AP_STA);
  WiFi.softAP(WIFI_AP_SSID, WIFI_AP_PASS);
  if (strcmp(WIFI_STA_SSID, "TU_WIFI_SSID") != 0) {
    WiFi.begin(WIFI_STA_SSID, WIFI_STA_PASS);
    uint32_t t0 = millis();
    while (WiFi.status() != WL_CONNECTED && millis() - t0 < 8000) delay(200);
  }
  MDNS.begin(MDNS_HOST);
  Serial.printf("AP IP: %s | STA IP: %s\n", WiFi.softAPIP().toString().c_str(), WiFi.localIP().toString().c_str());
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_PCA_OE, OUTPUT);
  digitalWrite(PIN_PCA_OE, HIGH); // Arranca con servos deshabilitados (cero golpes)
  pinMode(PIN_ESTOP, INPUT_PULLUP);

  Wire.begin(PIN_I2C_SDA, PIN_I2C_SCL);
  pwm.begin();
  pwm.setOscillatorFrequency(27000000);
  pwm.setPWMFreq(SERVO_FREQ_HZ);

  for (int i = 0; i < NUM_JOINTS; i++) {
    currentAngles[i] = JOINTS[i].homeAngle;
    targetAngles[i]  = JOINTS[i].homeAngle;
    writeServoAngle(i, currentAngles[i]);
  }
  delay(200);
  setEstop(false);

  setupWiFi();

  DefaultHeaders::Instance().addHeader("Access-Control-Allow-Origin", "*");
  DefaultHeaders::Instance().addHeader("Access-Control-Allow-Headers", "Content-Type");
  DefaultHeaders::Instance().addHeader("Access-Control-Allow-Methods", "GET,POST,OPTIONS");

  ws.onEvent(onWsEvent);
  server.addHandler(&ws);

  server.on("/api/status", HTTP_GET, [](AsyncWebServerRequest* req) {
    req->send(200, "application/json", buildStatusJson());
  });
  server.on("/api/home", HTTP_POST, [](AsyncWebServerRequest* req) {
    setHome();
    ws.textAll(buildStatusJson());
    req->send(200, "application/json", buildStatusJson());
  });
  server.on("/api/park", HTTP_POST, [](AsyncWebServerRequest* req) {
    setPark();
    ws.textAll(buildStatusJson());
    req->send(200, "application/json", buildStatusJson());
  });
  server.on("/api/scan", HTTP_POST, [](AsyncWebServerRequest* req) {
    setScan();
    ws.textAll(buildStatusJson());
    req->send(200, "application/json", buildStatusJson());
  });
  server.on("/api/pose", HTTP_POST, [](AsyncWebServerRequest* req) {}, nullptr,
    [](AsyncWebServerRequest* req, uint8_t* data, size_t len, size_t, size_t) {
      String body((char*)data, len);
      handleJsonCommand(body);
      req->send(200, "application/json", buildStatusJson());
    });
  server.on("/api/joint", HTTP_POST, [](AsyncWebServerRequest* req) {}, nullptr,
    [](AsyncWebServerRequest* req, uint8_t* data, size_t len, size_t, size_t) {
      JsonDocument doc;
      if (deserializeJson(doc, (char*)data, len) == DeserializationError::Ok) {
        doc["cmd"] = "joint";
        String out; serializeJson(doc, out);
        handleJsonCommand(out);
      }
      req->send(200, "application/json", buildStatusJson());
    });
  server.on("/api/estop", HTTP_POST, [](AsyncWebServerRequest* req) {}, nullptr,
    [](AsyncWebServerRequest* req, uint8_t* data, size_t len, size_t, size_t) {
      JsonDocument doc;
      bool active = true;
      if (deserializeJson(doc, (char*)data, len) == DeserializationError::Ok && doc["active"].is<bool>()) {
        active = doc["active"].as<bool>();
      }
      setEstop(active);
      ws.textAll(buildStatusJson());
      req->send(200, "application/json", buildStatusJson());
    });

  server.begin();
  lastStepMs = millis();
}

void loop() {
  ws.cleanupClients();

  // Botón físico E-Stop (activo en LOW)
  if (digitalRead(PIN_ESTOP) == LOW && !estopActive) {
    setEstop(true);
    ws.textAll(buildStatusJson());
  }

  // Interpolación suave de movimiento a 50 Hz (evita golpes mecánicos)
  uint32_t now = millis();
  if (!estopActive && now - lastStepMs >= 20) {
    float dt = (now - lastStepMs) / 1000.0f;
    lastStepMs = now;
    float maxDelta = maxSpeedDegPerSec * dt;
    bool moved = false;

    for (int i = 0; i < NUM_JOINTS; i++) {
      float diff = targetAngles[i] - currentAngles[i];
      if (fabsf(diff) > 0.1f) {
        float step = constrain(diff, -maxDelta, maxDelta);
        currentAngles[i] += step;
        writeServoAngle(i, currentAngles[i]);
        moved = true;
      }
    }
    if (moved && now - lastBroadcastMs >= 100) {
      lastBroadcastMs = now;
      ws.textAll(buildStatusJson());
    }
  }
}
