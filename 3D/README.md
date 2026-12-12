# Diseño Mecánico 3D — SOLIDWORKS 2025 (`18000`)

Todas las piezas diseñadas de este brazo seguirán el estándar del **Manual Maestro de Diseño CAD**:
- **100 % nativo SOLIDWORKS 2025 (`18000`)** (`0` `Sólido importado` en piezas propias, `1` sólido monolítico por pieza, curvas y fillets reales, cero chaflanes toscos).
- **Hardware real desde GrabCAD / fabricante** (nunca cajas inventadas para servos ni rodamientos).
- **Auditoría B-Rep `0.0000 mm³`** en todo el recorrido de los 6 ejes + auditoría independiente *Elephant–Goldfish*.
- **Imprimible en cama `250 × 250 mm`** en PETG (orientación `Z = 0`, mínimo o cero soportes).

---

## Hardware STEP Real a Descargar en `3D/Hardware_GrabCAD/`

Antes de cerrar el CAD definitivo y lanzar impresiones, se validará el ensamblaje con los modelos STEP reales de:
1. `DS3225_DS3235_Servo_25T.step` (`40.0 × 20.0 × 40.5 mm`, salida exacta del cable lateral inferior).
2. `MG996R_Servo_25T.step` (`40.0 × 20.0 × 40.7 mm`).
3. `MG90S_Servo.step` (`22.8 × 12.2 × 28.5 mm`, cable por extremo del eje).
4. `Horn_CNC_25T_20mm.step` (disco circular de aluminio con 4 roscas `M3`).
5. `Bearing_6004-2RS_20x42x12.step` (base giratoria J1, hueco pasacables `Ø20 mm`).
6. `Bearing_608-2RS_8x22x7.step` (apoyos opuestos de J2, J3 y J4).
7. `PCB_Brazo_90x65mm.step` (exportado desde tu diseño en KiCad para validar `0.0000 mm³` contra la bahía!).

---

## Arquitectura de Piezas (`3D/Piezas_SW2025/`)

1. **`01_Base_Fija_Bahia_PCB.SLDPRT`:** Base anclable (`4× M6`), alojamiento monolítico 360° para **`2× 6004-2RS`**, **bahía electrónica dedicada para la PCB `90.0 × 65.0 mm`** (cuna `+1.2 mm`/lado, separadores `4.0 mm` con insertos `M3`, ventanas abiertas traseras para `XT60`, `USB-C` y `E-Stop`) y canal pasacables interno.
2. **`02_Tapa_Inferior_Base_Ventilada.SLDPRT`:** Tapa de acceso rápido a la PCB con ventilación pasiva tipo chimenea.
3. **`03_Torreta_J1_Soporte_Hombro.SLDPRT`:** Eje hueco `Ø20 mm` (pasan todos los cables de J2–J6 por el centro), acoplado a `J1 (DS3225)` y cuna rígida para `J2 (DS3235SG)` + alojamiento `608-2RS` opuesto.
4. **`04_Eslabon_Hombro_160mm.SLDPRT`:** Doble horquilla rígida con acople `25T` de un lado y pivote sobre `608-2RS` del otro + canal pasacables integrado.
5. **`05_Eslabon_Antebrazo_145mm.SLDPRT`:** Aloja `J3 (DS3225)` y `J4 (MG996R)` con apoyo `608-2RS`.
6. **`06_Muneca_2DOF_J4_J5.SLDPRT`:** Horquilla compacta de bajo peso para `J4 (Pitch)` y `J5 (Roll)`.
7. **`07_Pinza_Paralela_MG90S.SLDPRT`:** Pinza paralela de 4 barras accionada por `MG90S` con mordazas antideslizantes.
