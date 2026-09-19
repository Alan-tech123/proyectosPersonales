# 00 — Física y expectativas

Este documento existe para que decidas **antes de gastar dinero**. Contiene todos los cálculos
que sostienen el proyecto, con los supuestos escritos para que puedas discutirlos o corregirlos.

---

## 1. Qué hace y qué no hace un fotobiorreactor

**Hace:** fotosíntesis. Consume CO₂ disuelto, produce O₂ y biomasa.

**No hace:** no filtra PM2.5 ni PM10, no destruye COVs (formaldehído, benceno), no elimina moho
ni bacterias del aire, no quita olores. Si tu problema de aire es cualquiera de esos, la
respuesta correcta es ventilación cruzada más un filtro HEPA, y cuesta menos.

Este proyecto vale la pena por tres razones honestas:

1. Es un sistema vivo de captura de CO₂ que puedes **medir con instrumentos propios**.
2. Produce biomasa real.
3. La instrumentación (ESP32, sensores, control) es un proyecto de ingeniería completo en sí mismo.

Que "purifique" el aire de la casa en el sentido coloquial, a escala casera, **no**. Abajo está
exactamente cuánto sí.

---

## 2. Constantes y conversiones

| Cantidad | Valor | Nota |
|---|---|---|
| Masa molar CO₂ | 44.01 g/mol | |
| CO₂ fijado por biomasa seca | **1.8 g CO₂ / g** | La espirulina es ~45–50 % carbono; 0.47 × 44/12 = 1.72. Rango real 1.7–1.9 |
| O₂ liberado | ~0.8 g O₂ / g CO₂ | Cociente fotosintético ~1.1 con nitrato como fuente de N |
| Exhalación de una persona | **~1,000 g CO₂/día** | Adulto sedentario, ~20 mol/día |
| Consumo de O₂ de una persona | ~840 g O₂/día | |
| Factor de emisión red eléctrica MX | **0.44 kg CO₂e/kWh** | Factor nacional SEMARNAT, orden de magnitud |

### Conversión ppm → gramos, corregida por la altitud de Guadalajara

Esta corrección importa y casi nadie la hace. Guadalajara está a **1,566 m**, donde la presión
atmosférica es ~**83.9 kPa** (0.83 atm), no 101.3 kPa.

    Volumen molar a 25 °C y 83.9 kPa = RT/P = 8.314 × 298.15 / 83,900 = 29.5 L/mol
    Densidad del CO₂                  = 44.01 / 29.5 = 1.49 g/L

    ┌──────────────────────────────────────────────────┐
    │  g CO₂ = ppm × 1e-6 × V_litros × 1.49            │   ← usar esta en GDL
    │  g CO₂ = ppm × 1e-6 × V_litros × 1.80            │   ← la de nivel del mar (17 % más alta)
    └──────────────────────────────────────────────────┘

Si usas la fórmula de nivel del mar aquí, **sobreestimas la captura en 17 %**. El script
`analisis/analizar_log.py` usa 1.49 por defecto y lo deja configurable.

**Consecuencia para los sensores:** el SCD4x mide por absorción óptica y necesita saber la
presión. Hay que llamar `setSensorAltitude(1566)` una vez (se guarda en EEPROM) o
`setAmbientPressure()` en cada arranque. Sin eso el error sistemático es de varios por ciento.
El **MH-Z19 no tiene compensación de presión**, y ese es el argumento fuerte para preferir un
SCD40/41/30 en Guadalajara aunque cueste más.

---

## 3. El límite real: área iluminada, no litros

El error más común al diseñar estos sistemas es pensar en volumen. La fotosíntesis la limitan los
fotones, y los fotones entran por una **superficie**. Un tanque de 200 L con 0.3 m² iluminados
produce lo mismo que uno de 30 L con 0.3 m² iluminados: el resto del volumen está a oscuras
(autosombreado) y solo respira.

**Techo práctico documentado para espirulina a cielo abierto: 10–20 g de biomasa seca / m² / día.**
Usamos 15 g/m²/día como valor de un sistema bien llevado al sol.

    CO₂ capturado ≈ área_iluminada [m²] × 15 [g/m²/día] × 1.8 = 27 g CO₂ / m² / día

### Tabla de escalado — cuánta superficie para cuánto efecto

| Configuración | Área iluminada | Biomasa/día | CO₂/día | % de 1 persona |
|---|---|---|---|---|
| Frasco 5 L (F0) | ~0.06 m² | 0.9 g | **1.6 g** | 0.16 % |
| Columna 20 L, Ø15 cm × 1 m (F3) | ~0.15 m² | 2.3 g | **4 g** | 0.4 % |
| 4 columnas en patio | ~0.6 m² | 9 g | **16 g** | 1.6 % |
| Panel de patio | 3.7 m² | 55 g | **100 g** | **10 %** |
| Azotea completa | **37 m²** | 555 g | **1,000 g** | **100 %** |

**El titular:** compensar la respiración de una sola persona requiere ~37 m² de algas a pleno sol,
cosechadas y mantenidas todos los días. Es una azotea entera. Ese es el número que nadie pone en
los videos de "pulmón casero", y es la razón por la que este proyecto se plantea como demostrador
medible y no como purificador.

### La misma tabla en litros (para dimensionar recipientes)

Con la relación área/volumen típica de cada geometría:

| Volumen | Geometría | Productividad efectiva | CO₂/día |
|---|---|---|---|
| 5 L | frasco cilíndrico | ~0.18 g/L/día | 1.6 g |
| 20 L | columna delgada Ø15 cm | ~0.12 g/L/día | 4 g |
| 20 L | cubeta ancha y baja | ~0.20 g/L/día | 7 g |

Nótese que la cubeta ancha gana a la columna del mismo volumen: más superficie. La columna se
elige por estética, por control térmico y porque burbujea mejor, no por rendimiento.

---

## 4. Segundo límite: transferencia de CO₂ desde el aire

Aunque tuvieras luz infinita, el carbono tiene que **entrar al agua**. A concentración ambiente
eso es lento porque la presión parcial del CO₂ es minúscula.

    CO₂ que pasa por el reactor = caudal_aire × ppm × 1.49 g/L

    A 2 L/min y 800 ppm:  2 × 1440 min × 800e-6 × 1.49 = 3.4 g CO₂/día  ← el techo absoluto

Es decir: **con 2 L/min de bomba de acuario, aunque el cultivo absorbiera el 100 % del CO₂ que
pasa, no puede capturar más de 3.4 g/día.** Y la eficiencia real de captura de aire ambiente
burbujeado está entre 5 % y 30 %.

Esto tiene tres consecuencias de diseño:

1. **El caudal de aire es un parámetro de primer orden.** Para el frasco de 5 L, 2–4 L/min.
   Para escalar, la bomba crece proporcionalmente.
2. **Burbuja fina y columna alta.** El tiempo de contacto y el área de interfaz mandan. Difusor de
   piedra fina o de barra, nunca una manguera desnuda.
3. **Aquí la espirulina tiene una ventaja química real.** Su medio Zarrouk lleva 8–16 g/L de
   bicarbonato de sodio a pH 9.5–10.5. Ese buffer de carbonatos **absorbe CO₂ del aire
   químicamente**, mucho mejor que agua neutra:

       CO₂ + CO₃²⁻ + H₂O  →  2 HCO₃⁻

   El medio funciona como esponja de CO₂, el alga consume el bicarbonato, y la capacidad de
   absorción se regenera. Por eso la espirulina es la elección correcta para un objetivo de
   captura, no solo por ser comestible.

---

## 5. Tercer límite: el balance energético (el incómodo)

### Con LED de pared

Para sostener 0.25 g/L/día en 5 L (1.25 g de biomasa al día) hacen falta, con rendimientos reales:

    Rendimiento fotónico casero        ≈ 0.7 g biomasa / mol de fotones absorbidos
    Fotones absorbidos necesarios      = 1.25 / 0.7 = 1.8 mol/día
    Captura geométrica (tira alrededor) ≈ 40 %  →  4.5 mol emitidos/día
    Eficacia LED blanco 6500 K          ≈ 2 µmol PAR / J
    Energía                             = 4.5 / 2e-6 = 2.25 MJ/día = 0.63 kWh/día
    Potencia sobre 16 h                 ≈ 40 W

Y entonces:

    Emitido por la red: 0.63 kWh × 440 g CO₂/kWh = 277 g CO₂/día
    Fijado por el cultivo:                            2.3 g CO₂/día
    ───────────────────────────────────────────────────────────────
    Balance neto: EMISOR de ~275 g CO₂/día. Ratio ≈ 120 : 1 en contra.

**Un fotobiorreactor iluminado con LED de la red emite ~120 veces más CO₂ del que captura.**
Añade el calentador de 25–50 W y empeora. Esto no es un defecto de este diseño: le pasa a todos.

### Con luz solar

Guadalajara recibe **5.5–6.5 kWh/m²/día** de irradiación global, de las mejores de México.

    6 kWh/m²/día = 21.6 MJ/m²/día
    Fracción PAR ≈ 45 %          → 9.7 MJ/m²/día
    Eficacia solar ≈ 4.6 µmol/J  → 45 mol fotones/m²/día

Un frasco de 5 L (~0.06 m² proyectados) intercepta ~2.7 mol/día → con 60 % absorbido y
0.7 g/mol → **~1.1 g de biomasa/día, gratis y sin emisiones.**

**Un frasco al sol rinde lo mismo que 40 W de LED, sin costar un peso de luz ni emitir CO₂.**

### Conclusión de diseño, sin rodeos

> Si el objetivo es purificar, el reactor va **en la ventana más soleada o en el patio**.
> El LED sirve para arrancar el cultivo, para invierno y para las pruebas controladas de medición,
> no como modo de operación permanente.

---

## 6. Cuarto límite: de noche el cultivo respira

A oscuras la espirulina consume O₂ y **produce** CO₂, típicamente entre 5 % y 15 % de su tasa de
fijación diurna. Un reactor en la recámara, sin luz nocturna, empeora ligeramente el CO₂ mientras
duermes. Es pequeño (fracciones de gramo) pero es real, y el protocolo de medición
(`06-protocolo-medicion-co2.md`) lo mide explícitamente en el paso de control a oscuras.

---

## 7. Dónde sí se puede demostrar un efecto medible

En un **volumen cerrado y pequeño**, los gramos se vuelven ppm visibles:

    Recámara de 30 m³ (30,000 L):
      1,000 ppm de CO₂ = 30,000 × 1000e-6 × 1.49 = 45 g de CO₂

    Quitar 10 g  →  caída de ~220 ppm     ← medible con cualquier SCD4x (±(50 ppm + 5 %))
    Quitar  2 g  →  caída de ~45 ppm      ← al borde del ruido, se necesita el método de cámara

En una **cámara de prueba de 60 L** el mismo cultivo produce pendientes enormes y fáciles de medir:

    Quitar 1.6 g de CO₂ de 60 L = 1.6 / (60 × 1.49e-6) = ~18,000 ppm de cambio potencial

Por eso la medición seria **no** se hace en la recámara: se hace en una caja sellada de 60–80 L
donde la señal es 500 veces mayor que el ruido del sensor. Ver `06-protocolo-medicion-co2.md`.

---

## 8. Objetivo de diseño verificable del proyecto

En vez de "purificar el aire", este proyecto persigue una meta que se puede ganar o perder con datos:

> **Demostrar, con dos métodos independientes que concuerden dentro del 25 %, una tasa de fijación
> de CO₂ medida del cultivo, y sostenerla durante 4 semanas consecutivas.**
>
> Métodos: (a) decaimiento de CO₂ en cámara cerrada con corrección de fuga, y
> (b) gravimetría de la biomasa cosechada y seca × 1.8.

Si al final la cifra es 1.6 g CO₂/día, el proyecto fue un **éxito**: mediste bien algo pequeño.
El fracaso sería reportar un número grande sin corregir la fuga de la cámara.

---

## 9. Supuestos que puedes discutir

Todos los números de arriba dependen de estos valores. Si tienes datos mejores, cámbialos y
recalcula:

| Supuesto | Valor usado | Rango defendible |
|---|---|---|
| Productividad areal al sol | 15 g/m²/día | 10–20 |
| Rendimiento fotónico | 0.7 g/mol | 0.5–1.3 |
| CO₂ por biomasa | 1.8 | 1.7–1.9 |
| Eficacia LED blanco | 2 µmol/J | 1.6–2.5 |
| Captura geométrica de la tira LED | 40 % | 25–60 |
| Factor de emisión de la red MX | 0.44 kg/kWh | 0.40–0.50 |
| Irradiación GDL | 6 kWh/m²/día | 5.5–6.5 |
