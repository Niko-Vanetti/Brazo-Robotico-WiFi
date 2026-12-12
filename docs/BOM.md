# Lista de Materiales (BOM) — Brazo Robótico Cobot WiFi 5-DOF + Pinza (Edición Ajedrez + Cámara)

> **Diseño industrial cobot cerrado (5 grados de libertad `J1–J5` + pinza de ajedrez, tablero `500 × 500 mm`):**  
> - **Carcasas cerradas robustas con tambores cilíndricos (`Ø88 / Ø78 / Ø64 / Ø48 mm`)**, cada pieza `≤ 246 mm` (cabe en 1 sola pieza en cama `250 × 250 mm`).  
> - **Alcance real `~520 mm`** (`L1 = 198 mm` + `L2 = 188 mm` + `Muñeca/Brida/Pinza = 135 mm`) — cubre todas las casillas de un tablero grande de torneo.  
> - Hombro J2 con **doble servo opuesto `2× DS3235SG` (`70 kg·cm`)** para levantar piezas pesadas con `FS ≥ 2.5×` y cero caída.  
> - **Cámara en muñeca (*eye-in-hand*)** integrada a `30°` para escanear el tablero completo y centrar cada ficha al bajar la pinza.

---

## 1. Servomotores (7 Servos para 6 Ejes — Hombro Doble)

| Eje | Articulación | Servo Recomendado | Par real (`6.8 V`) | Corriente bloqueo | Medidas (`mm`) | Cant. | Precio aprox. (US\$) |
| :---: | :--- | :--- | :---: | :---: | :---: | :---: | :---: |
| **J1** | Base giratoria (Yaw) | **DS3225** (25 kg, `270°`, `25T`) | `25 kg·cm` | `2.3 A` | `40.0 × 20.0 × 40.5` | **1** | \$14–18 |
| **J2** | **Hombro (Doble opuesto)** | **DS3235SG** (35 kg, `270°`, `25T`) | **`70 kg·cm` (par)** | `2× 3.5 A` | `40.0 × 20.0 × 40.5` | **2** | \$44–56 |
| **J3** | Codo (Pitch) | **DS3235SG** (35 kg, `270°`, `25T`) | `35 kg·cm` | `3.5 A` | `40.0 × 20.0 × 40.5` | **1** | \$22–28 |
| **J4** | Muñeca Pitch | **MG996R** (engr. metálicos, `180°`, `25T`) | `10–11 kg·cm` | `2.5 A` | `40.0 × 20.0 × 40.7` | **1** | \$5–8 |
| **J5** | Muñeca Roll (giro pinza) | **MG90S** (engr. metálicos, `180°`) | `2.2 kg·cm` | `0.8 A` | `22.8 × 12.2 × 28.5` | **1** | \$3–5 |
| **J6** | Pinza de Ajedrez (Gripper) | **MG90S** (engr. metálicos, `180°`) | `2.2 kg·cm` | `0.8 A` | `22.8 × 12.2 × 28.5` | **1** | \$3–5 |
| — | **Horns metálicos CNC** | **Disco circular aluminio `25T`** (4 roscas `M3`, Ø20 mm) | — | — | `Ø20 × 6 mm` | **5** | \$8–12 (pack) |

> [!IMPORTANT]
> **Por qué J2 lleva `2× DS3235SG` en oposición (canales `CH1` y `CH6` invertidos en firmware):** en un tablero grande (`500 × 500 mm`), extender el brazo a `520 mm` genera `~25–28 kg·cm` de par estático en el hombro. Un solo servo iría forzado; con dos `DS3235SG` opuestos obtienes **`70 kg·cm`**, cero pandeo y movimientos súper suaves y precisos para no tumbar fichas vecinas.

---

## 2. Cámara para Visión e Identificación de Fichas de Ajedrez

| Opción | Módulo Recomendado | Resolución / FOV | Ubicación en el Brazo | Ventaja | Precio aprox. |
| :--- | :--- | :---: | :--- | :--- | :---: |
| **A ⭐ (Recomendada)** | **ESP32-S3-CAM / OV2640** (o módulo **ESP32-CAM AI-Thinker**) con lente **gran angular `120°`** | `1600×1200` (UXGA) · WiFi MJPEG | **Cuna de cámara en muñeca J4** (`30°` inclinada hacia la pinza y el tablero) | Se conecta directo por WiFi a tu app/PC (OpenCV/YOLO) sin cable USB grueso; la misma PCB lo alimenta a `5 V` | \$9–15 |
| **B (Alternativa PC)** | **Módulo USB mini cámara `OV5640 / ELP` `25 × 25 mm`** (lente `100°–120°`) | `1080p` USB UVC | Misma cuna `25 × 25 mm` en la muñeca J4 | Plug-and-play directo a PC/Python OpenCV | \$15–22 |

> La cuna de cámara diseñada en la muñeca (`06_Muneca_Con_Camara.SLDPRT`) acepta **ambos formatos** (`ESP32-CAM 27 × 40 mm` y módulo `25 × 25 mm`), mirando en `30°` hacia abajo para ver **todo el tablero `8 × 8` desde la `Pose Escaneo`** y centrar cada ficha con precisión milimétrica al bajar.

---

## 3. Rodamientos Comerciales ISO (`d × D × B` en mm)

| Código ISO | Medidas (`d × D × B`) | Ubicación en el Brazo | Por qué este rodamiento | Cant. | Precio aprox. (US\$) |
| :--- | :---: | :--- | :--- | :---: | :---: |
| **`6004-2RS`** | **`20 × 42 × 12 mm`** | **Base giratoria J1** (par en tándem axial/radial) | Hueco central **`Ø20 mm`** para pasar los cables de todos los servos + cámara por dentro del eje; altísima rigidez al vuelco | **2** | \$4–8 (par) |
| **`608-2RS`** | **`8 × 22 × 7 mm`** | **Pivotes opuestos de J3 (Codo) y J4 (Muñeca)** *(J2 ya apoya en ambos lados con sus 2 servos)* | Elimina carga radial sobre los ejes de los servos | **2** | \$2–3 |

---

## 4. Tornillería Estándar e Insertos Térmicos (`100 % M3+`)

| Elemento | Especificación Exacta | Uso | Cant. (con reserva) |
| :--- | :--- | :--- | :---: |
| **Insertos térmicos latón** | **`M3 × 4 mm × OD 5.0 mm`** (moleteado diagonal, taladro `Ø4.20 mm`) | Servos, PCB `90×65`, tapas, cuna cámara y articulaciones | 55 uds |
| **Tornillos Allen DIN 912** | **`M3 × 10 mm`** | Horns metálicos `25T`, fijación PCB y cuna cámara | 45 uds |
| **Tornillos Allen DIN 912** | **`M3 × 15 mm`** | Fijación de servos `DS3225 / DS3235SG / MG996R` | 35 uds |
| **Tornillos Allen DIN 912** | **`M3 × 20 mm`** | Uniones estructurales y base | 25 uds |
| **Tornillos `M8 × 25 mm`** (o eje `Ø8 mm`) | Con arandela + tuerca *Nyloc* | Pivotes de los 2 rodamientos `608-2RS` (J3 y J4) | 2 uds |
| **Tornillos de anclaje base** | **`M6 × 25 mm`** + arandela + tuerca | Fijar la base a mesa/tablero junto al tablero de ajedrez | 4 uds |
| **Cables extensores servo** | Cable silicona 3 hilos (`22 AWG`, `50 cm` y `70 cm`) | Ruteo interno por canales + hueco `Ø20 mm` de la base | 8 uds |

---

## 5. Electrónica y Alimentación (para tu PCB `90 × 65 mm`)

| Componente | Especificación Recomendada | Notas | Cant. |
| :--- | :--- | :--- | :---: |
| **Microcontrolador WiFi** | **ESP32-S3 DevKitC-1** *(o **ESP32-WROOM-32 DevKit v1**)* | Control WiFi AP/STA, WebSocket, HTTP API e I2C | 1 |
| **Controlador PWM 16 ch** | **PCA9685** (TSSOP-28 o módulo I2C `0x40`) | 7 canales usados (`CH0–CH6`) + 9 libres | 1 |
| **Fuente de poder principal** | **Fuente DC `12 V / 15 A`** | Alimenta los 7 servos con holgura incluso bajo pico | 1 |
| **Regulador Buck Servos** | **Buck DC-DC `12 V → 6.8 V`, `15 A`** | Riel `V_SERVO` (`6.8 V` exactos = par máximo en `DS3235SG`) | 1 |
| **Regulador Buck Lógica + Cam** | **Buck DC-DC `12 V → 5.0 V`, `3 A`** (separado) | Alimenta ESP32 + `ESP32-CAM` sin caídas ni reinicios | 1 |
| **Capacitores de filtro** | **`2× 2200 µF / 16 V`** electrolíticos + `100 nF` cerámicos | Pegados a headers `J1..J6` | 2+ |
| **Protección y Corte** | **`XT60`** + **Fusible `15 A`** + **Seta/Interruptor E-Stop** | Corte físico inmediato de servos | 1 |

---

## 6. Filamento Estimado (Cama `250 × 250 mm`)

* **Material:** **PETG** (estructura rígida) + opcional puntas de pinza en **TPU** (o tira de goma espuma EVA) para sujetar piezas de ajedrez sin resbalar.
* **Consumo estimado:** `~850 – 980 g` (1 bobina de `1 kg`).
