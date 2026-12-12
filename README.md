# Brazo Robótico WiFi 6-DOF (ESP32 + PCB Propia + SOLIDWORKS 2025)

Brazo robótico de escritorio de **6 grados de libertad (5 ejes + pinza)** controlado por **ESP32 sobre WiFi** con API abierta (**WebSocket + HTTP REST**) para recibir órdenes desde una **app web universal** o desde **cualquier otro dispositivo ESP32 / PC / móvil** en la red.

---

## Arquitectura del Proyecto

| Subsistema | Decisión de Ingeniería | Documentación |
| :--- | :--- | :--- |
| **Mecánica (6-DOF)** | Alcance útil `~390 mm`, carga útil `350–500 g`, PETG/PLA en cama `250 × 250 mm`, **100 % rodamientos ISO (`6004-2RS` + `608-2RS`)**, cero carga radial en ejes de servo, horns CNC metálicos `25T` | [docs/BOM.md](docs/BOM.md) · [3D/README.md](3D/README.md) |
| **Actuadores** | `1× DS3235SG` (35 kg·cm, Hombro) + `2× DS3225` (25 kg·cm, Base/Codo) + `2× MG996R` metálicos (Muñeca) + `1× MG90S` metálico (Pinza) | [docs/BOM.md](docs/BOM.md) |
| **PCB Personalizada** | Huella congelada **`90.0 × 65.0 mm`** (`4× M3` en `82 × 57 mm`), **ESP32 + PCA9685** (16 ch PWM I2C) + potencia `6.8 V / 10 A` + bahía integrada en la base del brazo | [docs/PCB_SPEC.md](docs/PCB_SPEC.md) |
| **Firmware WiFi** | ESP32 (PlatformIO / Arduino) en modo **AP + STA**, servidor **WebSocket** (`ws://<ip>/ws`) y **REST JSON** (`POST /api/pose`), movimiento suave con rampa de velocidad, `Home`, `Park` y `E-Stop` | [firmware/esp32_brazo_wifi](firmware/esp32_brazo_wifi) · [docs/API_WIFI.md](docs/API_WIFI.md) |
| **App Universal** | App Web HTML autocontenida (funciona en móvil, tablet o PC sin instalar nada) + protocolo JSON directo para que otro ESP32 controle el brazo | [app/index.html](app/index.html) |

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
