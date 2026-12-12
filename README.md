# Brazo Robótico Cobot WiFi 6-DOF + Pinza Retráctil de Ajedrez (ESP32 + PCB Propia + SOLIDWORKS 2025)

Brazo robótico estilo **cobot industrial cerrado de 6 grados de libertad (`J1–J6`) + pinza paralela retráctil de ajedrez (4 piezas móviles)** controlado por **ESP32 sobre WiFi** con API abierta (**WebSocket + HTTP REST**) para recibir órdenes desde una **app web universal** o desde **cualquier otro dispositivo ESP32 / PC / móvil** en la red. Pedestal atornillado a mesa (`6× M6` avellanados + pasacables bajo mesa), **bahía integrada para PCB `90 × 65 mm`**, alcance para tablero grande (`500 × 500 mm`), **cámara integrada a `30°` en la muñeca** y **ensamblaje `.SLDASM` 100 % movible en SOLIDWORKS 2025 (`18000`)**.

![Vista Isométrica Ensamble Cobot 6-DOF Movible Ajedrez](3D/Vista_Ensamble_ISO.png)

---

## Arquitectura del Proyecto

| Subsistema | Decisión de Ingeniería | Documentación |
| :--- | :--- | :--- |
| **Mecánica (Cobot 6-DOF + Pinza Retráctil)** | **Carcasas cerradas robustas, tambores `Ø88/Ø78/Ø64/Ø60/Ø48 mm`, J4 Antebrazo Roll + Pinza paralela retráctil (`14–42 mm`)**, pedestal atornillado a mesa `6× M6`, **ensamblaje `.SLDASM` movible (`18` relaciones, `0.0000 mm³` colisiones)** | [docs/BOM.md](docs/BOM.md) · [3D/Piezas_SW2025/Ensamble_Cobot_6DOF_Movible.SLDASM](3D/Piezas_SW2025/Ensamble_Cobot_6DOF_Movible.SLDASM) |
| **Actuadores (7 servos)** | **`2× DS3235SG`** opuestos en Hombro (`70 kg·cm`) + `1× DS3235SG` (Codo) + `1× DS3225` (Base) + `1× MG996R` (Muñeca Pitch) + `2× MG90S` (Roll + Pinza de ajedrez) | [docs/BOM.md](docs/BOM.md) |
| **Cámara de Visión** | Cuna *eye-in-hand* en muñeca J4 (`30°` hacia tablero/pinza) compatible con **ESP32-CAM (`OV2640`)** y mini cámara USB `25 × 25 mm` | [docs/BOM.md](docs/BOM.md) · [app/index.html](app/index.html) |
| **PCB Personalizada** | Huella congelada **`90.0 × 65.0 mm`** (`4× M3` en `82 × 57 mm`), **ESP32 + PCA9685** (16 ch PWM I2C) + potencia `6.8 V / 15 A` + `5 V / 3 A` cámara/lógica en bahía integrada | [docs/PCB_SPEC.md](docs/PCB_SPEC.md) |
| **Firmware WiFi** | ESP32 (PlatformIO / Arduino) en modo **AP + STA**, **WebSocket** (`ws://<ip>/ws`) y **REST JSON**, sincronización espejo J2A/J2B, `Home`, `Scan` (ajedrez), `Park` y `E-Stop` | [firmware/esp32_brazo_wifi](firmware/esp32_brazo_wifi) · [docs/API_WIFI.md](docs/API_WIFI.md) |
| **App Universal** | App Web HTML autocontenida (control 6 ejes + stream cámara MJPEG + pose de escaneo + secuencias) + API JSON para control desde otro ESP32 | [app/index.html](app/index.html) |

---

## Estructura del Repositorio

```text
Brazo-Robotico-WiFi/
├── README.md                  # Este archivo
├── docs/
│   ├── BOM.md                 # Lista completa de compra (servos, rodamientos ISO, tornillos, electrónica)
│   ├── PCB_SPEC.md            # Plano mecánico exacto (90×65 mm), pinout, potencia y guía KiCad
│   └── API_WIFI.md            # Protocolo JSON (WebSocket + HTTP) y ejemplo cliente ESP32-a-ESP32
├── firmware/
│   └── esp32_brazo_wifi/      # Proyecto PlatformIO listo para ESP32 / ESP32-S3 + PCA9685
├── app/
│   └── index.html             # App Web Universal de control en tiempo real (6 ejes + presets + secuencias)
└── 3D/
    ├── README.md              # Plan CAD SOLIDWORKS 2025 (18000), bahía PCB y modelos GrabCAD
    ├── Hardware_GrabCAD/      # Modelos STEP reales de servos y rodamientos
    └── Piezas_SW2025/         # Piezas y ensamblaje nativos SOLIDWORKS 2025 (18000)
```

---

## Hoja de Ruta (Orden de Ejecución)

1. **Fase 0 — Compra de Hardware y Diseño de PCB (ACTUAL):**
   - Revisar y comprar servos, rodamientos ISO, insertos `M3` y fuente según [docs/BOM.md](docs/BOM.md).
   - Diseñar la PCB en KiCad respetando la huella congelada **`90.0 × 65.0 mm`** de [docs/PCB_SPEC.md](docs/PCB_SPEC.md).
2. **Fase 1 — CAD Nativo SOLIDWORKS 2025 (`18000`):**
   - Descargar los STEP reales de `DS3225/DS3235`, `MG996R`, `MG90S`, `6004-2RS` y `608-2RS` en `3D/Hardware_GrabCAD/`.
   - Modelar la base con **bahía dedicada para la PCB (`90 × 65 mm`)**, torre giratoria, brazo, antebrazo, muñeca 2-DOF y pinza paralela con auditoría B-Rep (`0.0000 mm³`) + Goldfish.
3. **Fase 2 — Impresión FDM, Armado y Calibración WiFi:**
   - Imprimir en PETG (cama `250 × 250 mm`, sin soportes innecesarios), flashear `firmware/esp32_brazo_wifi` y controlar desde `app/index.html` u otro ESP32.
