# Protocolo WiFi Universal — API HTTP REST + WebSocket

El brazo robótico expone un servidor WiFi ligero en el ESP32 que acepta órdenes desde:
1. La **App Web Universal** ([app/index.html](../app/index.html)) en cualquier móvil, tablet o PC.
2. **Cualquier otro ESP32 / Arduino WiFi / Raspberry Pi / script Python** enviando JSON por HTTP o WebSocket.

---

## 1. Modos de Red WiFi

- **Modo Estación (STA):** se conecta a tu router WiFi y responde en su IP local (y opcionalmente por mDNS en `http://brazo.local`).
- **Modo Punto de Acceso (AP fallback):** si no encuentra router, crea la red `Brazo-Robotico-WiFi` (`pass: 12345678`) en **`192.168.4.1`** para conectarse directo desde el móvil u otro ESP32.

---

## 2. Endpoints HTTP REST (`http://<IP_BRAZO>`)

| Método | Ruta | Descripción | Ejemplo Body JSON |
| :---: | :--- | :--- | :--- |
| `GET` | `/api/status` | Devuelve estado actual, ángulos objetivo/actuales y estado `estop` | — |
| `POST` | `/api/pose` | Mueve uno o varios ejes suavemente a los ángulos indicados | `{"j1":135,"j2":120,"j3":110,"j4":90,"j5":90,"j6":45,"speed":60}` |
| `POST` | `/api/joint` | Mueve un solo eje (`id` de `1` a `6`) | `{"id":2,"angle":150,"speed":50}` |
| `POST` | `/api/home` | Lleva los 6 ejes suavemente a la posición `Home` segura | `{}` |
| `POST` | `/api/park` | Lleva el brazo a la pose de descanso (mínimo par en reposo) | `{}` |
| `POST` | `/api/estop` | **Paro de emergencia inmediato** (deshabilita `PCA_OE` en hardware) | `{"active":true}` |

> `speed` es la velocidad máxima en grados/segundo (`10` a `180 °/s`, por defecto `60 °/s`) para evitar golpes bruscos y rebotes mecánicos.

---

## 3. WebSocket en Tiempo Real (`ws://<IP_BRAZO>/ws`)

Acepta los mismos objetos JSON con un campo `"cmd"`:

```json
{"cmd": "pose", "j1": 135, "j2": 120, "j3": 140, "j4": 90, "j5": 90, "j6": 60, "speed": 70}
```
```json
{"cmd": "joint", "id": 6, "angle": 100, "speed": 90}
```
```json
{"cmd": "home"}
```
```json
{"cmd": "park"}
```
```json
{"cmd": "estop", "active": true}
```

Cada cambio de estado emite un broadcast JSON a todos los clientes conectados (app web + otros ESP32):
```json
{"type":"status","estop":false,"angles":[135.0,120.0,140.0,90.0,90.0,60.0],"targets":[135.0,120.0,140.0,90.0,90.0,60.0]}
```

---

## 4. Ejemplo: Cómo Controlar el Brazo desde OTRO ESP32 por WiFi

Cualquier otro ESP32 (un mando con joysticks, un guante con sensores o el propio Bangboo) solo necesita hacer un `HTTP POST` de 5 líneas:

```cpp
#include <WiFi.h>
#include <HTTPClient.h>

void enviarPoseAlBrazo(const char* ipBrazo, float j1, float j2, float j3, float j4, float j5, float j6) {
  HTTPClient http;
  http.begin(String("http://") + ipBrazo + "/api/pose");
  http.addHeader("Content-Type", "application/json");
  String payload = "{\"j1\":" + String(j1,1) + ",\"j2\":" + String(j2,1) +
                   ",\"j3\":" + String(j3,1) + ",\"j4\":" + String(j4,1) +
                   ",\"j5\":" + String(j5,1) + ",\"j6\":" + String(j6,1) +
                   ",\"speed\":60}";
  http.POST(payload);
  http.end();
}
```
