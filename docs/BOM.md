# Lista de Materiales (BOM) — Brazo Robótico WiFi 6-DOF

> **Criterio de selección:** Todo el hardware es comercial estándar, fácil de conseguir por internet (Amazon / AliExpress / ferretería industrial), **100 % tornillería `M3` en adelante** (cero `M2`), rodamientos ISO económicos con hueco central pasacables y servos de tamaño estándar (`40 × 20 × 40.5 mm`, estriado `25T`) con modelos CAD reales disponibles.

---

## 1. Servomotores (6 Ejes)

| Eje | Articulación | Servo Recomendado | Par real (`6.8 V`) | Corriente bloqueo | Medidas (`mm`) | Cant. | Precio aprox. (US\$) |
| :---: | :--- | :--- | :---: | :---: | :---: | :---: | :---: |
| **J1** | Base giratoria (Yaw) | **DS3225** (25 kg, `270°`, `25T`) | `24.5–25 kg·cm` | `2.3 A` | `40.0 × 20.0 × 40.5` | 1 | \$14–18 |
| **J2** | Hombro (Pitch — carga máx.) | **DS3235SG** (35 kg, `270°`, `25T`) | `35–42 kg·cm` | `3.2–3.9 A` | `40.0 × 20.0 × 40.5` | 1 | \$22–28 |
| **J3** | Codo (Pitch) | **DS3225** (25 kg, `270°`, `25T`) | `24.5–25 kg·cm` | `2.3 A` | `40.0 × 20.0 × 40.5` | 1 | \$14–18 |
| **J4** | Muñeca Pitch | **MG996R** (engr. metálicos, `180°`, `25T`) | `10–11 kg·cm` | `2.5 A` | `40.0 × 20.0 × 40.7` | 1 | \$5–8 |
| **J5** | Muñeca Roll (giro pinza) | **MG996R** (engr. metálicos, `180°`, `25T`) | `10–11 kg·cm` | `2.5 A` | `40.0 × 20.0 × 40.7` | 1 | \$5–8 |
| **J6** | Pinza (Gripper) | **MG90S** (engr. metálicos, `180°`) | `2.2 kg·cm` | `0.8 A` | `22.8 × 12.2 × 28.5` | 1 | \$3–5 |
| — | **Horns metálicos CNC** | **Disco circular aluminio `25T`** (4 roscas `M3`, Ø20 mm) | — | — | `Ø20 × 6 mm` | **5** | \$8–12 (pack) |

> [!IMPORTANT]
> **Compra SIEMPRE horns metálicos circulares `25T` de aluminio** (para J1–J5). Los horns plásticos se barren bajo el par de un `DS3225/DS3235`.  
> Si quieres margen extra en J4 (muñeca), puedes sustituir el `MG996R` de J4 por un tercer `DS3225` (misma carcasa `40 × 20 × 40.5 mm`, encaje idéntico).

---

## 2. Rodamientos Comerciales ISO (`d × D × B` en mm)

| Código ISO | Medidas (`d × D × B`) | Ubicación en el Brazo | Por qué este rodamiento | Cant. | Precio aprox. (US\$) |
| :--- | :---: | :--- | :--- | :---: | :---: |
| **`6004-2RS`** | **`20 × 42 × 12 mm`** | **Base giratoria J1** (par en tándem axial/radial) | Hueco central **`Ø20 mm`** para pasar todos los cables por dentro del eje sin enredos + aguanta momentos de vuelco enormes; baratísimo en cualquier repuesto | **2** | \$4–8 (par) |
| **`608-2RS`** | **`8 × 22 × 7 mm`** | **Pivote opuesto de J2 (Hombro), J3 (Codo) y J4 (Muñeca)** | Descarga el 100 % del peso lateral del eje del servo (rodamiento estándar de patineta/impresora 3D) | **3** | \$2–4 (pack) |

---

## 3. Tornillería Estándar e Insertos Térmicos (`100 % M3+`)

| Elemento | Especificación Exacta | Uso | Cant. (con reserva) |
| :--- | :--- | :--- | :---: |
| **Insertos térmicos latón** | **`M3 × 4 mm × OD 5.0 mm`** (moleteado diagonal, taladro `Ø4.20 mm`) | Fijación de servos, PCB, tapas y articulaciones en PETG | 45 uds |
| **Tornillos Allen DIN 912** | **`M3 × 10 mm`** | Horns metálicos `25T`, fijación PCB y tapas | 40 uds |
| **Tornillos Allen DIN 912** | **`M3 × 15 mm`** | Fijación de servos `DS3225 / DS3235 / MG996R` | 30 uds |
| **Tornillos Allen DIN 912** | **`M3 × 20 mm`** | Uniones estructurales de eslabones y carcasa base | 20 uds |
| **Arandelas planas `M3`** | DIN 125 (`Ø3.2 × Ø7 mm`) | Reparto de carga sobre plástico | 50 uds |
| **Tuercas autoblocantes `M3`** | DIN 985 (*Nyloc*) | Articulaciones y pinza | 20 uds |
| **Tornillos de anclaje base** | **`M6 × 25 mm`** + arandela + tuerca | Fijar la base a mesa/tablero de trabajo (evita vuelco) | 4 uds |
| **Cables extensores servo** | Cable silicona 3 hilos (`22 AWG`, `30 cm` y `50 cm`) | Ruteo interno por el hueco `Ø20 mm` de la base | 6 uds |

---

## 4. Electrónica y Alimentación (para la PCB de Niko)

| Componente | Especificación Recomendada | Notas | Cant. |
| :--- | :--- | :--- | :---: |
| **Microcontrolador WiFi** | **ESP32-S3 DevKitC-1** *(o **ESP32-WROOM-32 DevKit v1**)* | Control WiFi AP/STA, WebSocket, HTTP API e I2C | 1 |
| **Controlador PWM 16 ch** | **PCA9685** (chip TSSOP-28 o módulo I2C `0x40`) | PWM 12-bit sin jitter; 6 canales usados + 10 libres para expansiones | 1 |
| **Fuente de poder principal** | **Fuente DC `12 V / 10 A`** (o **`7 V / 10 A`** directa) | Recomendado `12 V 10 A` + Buck dedicado `6.8 V / 12–15 A` | 1 |
| **Regulador Buck Servos** | **Buck DC-DC `12 V → 6.8 V`, mínimo `10–15 A`** (ej. XL4016 / LM25118 / módulo 300 W) | Alimenta el riel `V_SERVO` de los 6 servos (`6.8 V` exactos = par máximo) | 1 |
| **Regulador Buck Lógica** | **Buck DC-DC `12 V → 5.0 V`, `2–3 A`** (separado del riel de servos) | Evita reinicios (*brown-out*) del ESP32 cuando arrancan los servos | 1 |
| **Capacitores de filtro** | **`2× 2200 µF / 16 V`** electrolíticos + `100 nF` cerámicos | En riel `V_SERVO` junto a los pines de servos para absorber picos | 2+ |
| **Protección y Corte** | **Conector `XT60`** (o bornera `20 A`) + **Fusible `15 A`** + **Interruptor / Seta E-Stop** | Corte físico inmediato de potencia de servos sin apagar el ESP32 | 1 |

---

## 5. Filamento Estimado (Impresión FDM Cama `250 × 250 mm`)

* **Material recomendado:** **PETG** (mejor resistencia térmica y a fatiga que PLA en articulaciones con carga).
* **Consumo estimado total:** `~650 – 850 g` (1 bobina de `1 kg` alcanza con margen).
