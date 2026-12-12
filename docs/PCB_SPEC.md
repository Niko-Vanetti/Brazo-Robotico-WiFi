# Especificación Mecánica y Eléctrica de la PCB (`90 × 65 mm`)

Este documento congela las **medidas mecánicas, taladros, zonas de conectores y pinout** para que diseñes la PCB en KiCad con la garantía de que encajará con **`0.0000 mm³` de colisión** dentro de la bahía electrónica de la base del brazo robótico.

---

## 1. Huella Mecánica Congelada (Estándar para la Bahía CAD)

```text
          <-------------------- 90.0 mm -------------------->
        +-----------------------------------------------------+  ^
        | (O) 4,4      [ZONA CONECTORES TRASEROS]     86,4 (O)|  |
        |               [XT60 / 12V]  [E-STOP]  [USB-C ESP32] |  |
        |                                                     |  |
        |   [BUCK 5V]        [ESP32 DevKit / S3]              | 65.0 mm
        |                                                     |  |
        |   [BUCK 6.8V]      [PCA9685 I2C]   [2x 2200uF]      |  |
        |                                                     |  |
        | (O) 4,61  [HEADERS SERVOS J1..J6 (3x6)]    86,61 (O)|  |
        +-----------------------------------------------------+  v
                                  |
                         Hacia hueco Ø20 mm
                       (eje central del brazo)
```

| Parámetro Mecánico | Valor Congelado | Cómo lo alojará la Base CAD |
| :--- | :---: | :--- |
| **Tamaño exterior de la PCB** | **`90.0 × 65.0 mm`** | Cuna holgada **`92.4 × 67.4 mm`** (`+1.2 mm`/lado — jamás carriles ajustados) |
| **Espesor de PCB** | `1.6 mm` (FR4 estándar) | Apoyada sobre 4 separadores de esquina con inserto térmico `M3` |
| **Radio de esquinas** | **`R = 3.0 mm`** | Coincide con las esquinas internas redondeadas de la bahía |
| **4 Taladros de montaje** | **`Ø3.2 mm`** (para tornillo `M3`) | Patrón exacto **`82.0 × 57.0 mm`** (centros a `4.0 mm` de cada borde) |
| **Zona libre alrededor de taladros** | `Ø7.0 mm` libre de pistas/componentes | Para cabeza Allen DIN 912 `M3` + arandela |
| **Luz inferior (bajo la PCB)** | **`≥ 4.0 mm`** garantizados | Protege pines soldados, componentes SMD traseros y flujo de aire |
| **Altura libre superior** | **`≥ 26.0 mm`** garantizados | Espacio sobrado para ESP32 en headers hembra + capacitores + borneras |
| **Borde trasero (`Y = 0 mm`)** | **Ventana trasera abierta en la carcasa** | Coloca aquí: entrada de potencia (`XT60` o bornera `20 A`), puerto **`USB-C`** del ESP32 y bornera de **interruptor / E-Stop** |
| **Borde delantero (`Y = 65 mm`)** | **Canal pasacables directo al eje `Ø20 mm`** | Coloca aquí la fila de **6 conectores de servo (`3 pines: SIG / V_SERVO / GND`)** mirando hacia el interior/centro de la base |

---

## 2. Arquitectura Eléctrica y Potencia (Reglas Anti-Reinicios)

1. **Rieles de alimentación separados (masa común `GND` en estrella):**
   - **`V_IN` (`12 V / 10 A`):** entra por conector `XT60` (o bornera `20 A`) → pasa por **fusible `15 A`** → se divide en:
     - **Rama Lógica:** `Buck 12 V → 5.0 V (2 A)` → alimenta `5V/VIN` del ESP32 y `VCC` (`3.3 V` o `5 V`) del `PCA9685`.
     - **Rama Potencia Servos:** pasa por **interruptor físico / E-Stop** (o MOSFET de corte de alta corriente) → `Buck 12 V → 6.8 V (10–15 A)` → riel **`V_SERVO`** de los 6 headers de servo.
2. **Ancho de pistas de potencia (`V_SERVO` y `GND`):**
   - Picos simultáneos posibles: **`10 – 14 A`**.
   - Usar **planos de cobre (polígonos) de `≥ 6 mm` de ancho** en **ambas caras** (cobre `2 oz` recomendado, o `1 oz` con ventana sin máscara de soldadura para estañar refuerzo) + **`2× 2200 µF / 16 V`** electrolíticos pegados a los headers `J1..J6`.
3. **Protección de señales PWM:**
   - Resistencia serie de **`220 Ω`** en cada salida PWM `CH0..CH5` del `PCA9685` hacia el pin `SIG` de cada servo (protege el PCA9685 contra cortos o inversión).
   - Pin **`OE` (Output Enable, activo en BAJO)** del `PCA9685` conectado a un GPIO del ESP32 con resistencia **pull-up `10 kΩ` a `3.3 V`** → al encender o resetear el ESP32, **todos los servos arrancan deshabilitados sin dar golpes bruscos** hasta que el firmware inicializa!

---

## 3. Mapa de Pines Congelado (ESP32 / ESP32-S3 ↔ PCA9685)

| Señal | ESP32-WROOM-32 | ESP32-S3 DevKitC | Función |
| :--- | :---: | :---: | :--- |
| **`I2C_SDA`** | `GPIO 21` | `GPIO 8` | Bus I2C hacia `PCA9685` (pull-up `4.7 kΩ` a `3.3 V`) |
| **`I2C_SCL`** | `GPIO 22` | `GPIO 9` | Bus I2C hacia `PCA9685` (pull-up `4.7 kΩ` a `3.3 V`) |
| **`PCA_OE`** | `GPIO 25` | `GPIO 10` | Output Enable del `PCA9685` (`LOW` = servos activos, `HIGH` = E-Stop/deshabilitados) |
| **`ESTOP_IN`** | `GPIO 26` | `GPIO 11` | Entrada botón físico E-Stop (activo en LOW con `INPUT_PULLUP`) |
| **`STATUS_LED`** | `GPIO 2` | `GPIO 48` | LED de estado WiFi / movimiento |

### Asignación de Canales del `PCA9685` (Dirección I2C `0x40`, frecuencia `50 Hz`)

| Canal PCA9685 | Eje | Articulación | Servo | Rango Ángulo |
| :---: | :---: | :--- | :--- | :---: |
| **`CH0`** | **J1** | Base (Yaw) | `DS3225` (`270°`) | `0° – 270°` (`Home = 135°`) |
| **`CH1`** | **J2A** | Hombro Izq (Maestro) | `DS3235SG` (`270°`) | `30° – 240°` (`Home = 135°`) |
| **`CH2`** | **J3** | Codo (Pitch) | `DS3235SG` (`270°`) | `20° – 250°` (`Home = 135°`) |
| **`CH3`** | **J4** | Muñeca Pitch | `MG996R` (`180°`) | `10° – 170°` (`Home = 90°`) |
| **`CH4`** | **J5** | Muñeca Roll | `MG90S` (`180°`) | `0° – 180°` (`Home = 90°`) |
| **`CH5`** | **J6** | Pinza de Ajedrez | `MG90S` (`180°`) | `20° (abierta) – 110° (cerrada)` |
| **`CH6`** | **J2B** | **Hombro Der (Esclavo invertido)** | `DS3235SG` (`270°`) | Espejo exacto `270° - J2A` (sincronizado en firmware!) |
| **`5V_CAM`** | — | **Header `5 V / GND` (2 pines)** | `ESP32-CAM` / Cámara | Alimentación limpia desde el Buck lógico `5 V / 3 A` (no desde `V_SERVO`!) |
| `CH7 – CH15` | — | **Reserva** | Libres en header auxiliar | Expansiones futuras / LEDs de tablero |
