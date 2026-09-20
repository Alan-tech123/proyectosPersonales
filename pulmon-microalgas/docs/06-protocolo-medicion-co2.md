# 06 — Protocolo de medición de CO₂

Este es el documento que decide si el proyecto vale algo. Medir mal la captura de CO₂ es trivial y
da números grandes y halagadores; medirla bien da números pequeños y defendibles.

**El error clásico:** meter el reactor a un cuarto, ver que el CO₂ baja, y atribuírselo al alga.
El CO₂ de un cuarto baja solo, porque se fuga hacia afuera. Sin medir la fuga por separado,
cualquier número que reportes es principalmente la fuga.

---

## 1. Por qué en una cámara y no en la recámara

| | Recámara (30 m³) | **Cámara de prueba (60 L)** |
|---|---|---|
| CO₂ total a 1,000 ppm | 45 g | 0.089 g |
| Efecto de capturar 1.6 g/día | ~35 ppm/día | **~18,000 ppm/día potenciales** |
| Contra el ruido del sensor (±50 ppm + 5 %) | Indistinguible | Señal enorme |
| Fuga | Imposible de controlar (puertas, gente) | Medible y reproducible |

En la recámara, la señal de un reactor de 5 L está por debajo del ruido del sensor. En una caja de
60 L, la misma alga produce pendientes que se ven a simple vista en la gráfica. **La medición
seria se hace en la caja.** Lo de la recámara es la pregunta final, y se responde por cálculo a
partir del dato de la caja, no midiendo directo.

---

## 2. Material

- **Caja transparente sellable de 60–80 L** (caja de plástico con tapa, o una hielera transparente).
  Cinta de aislar o tape de ducto para sellar la tapa y los pasos de cable.
- **Sensor SCD41/SCD40/SCD30** con `setSensorAltitude(1566)` ya configurado.
- El reactor completo, funcionando.
- Una extensión y un multicontacto que entren por un paso sellado con plastilina o silicón.
- Cronómetro (lo da el firmware).

**Volumen efectivo de gas:**

    V_gas = V_caja − V_ocupado_por_el_reactor

Para una caja de 60 L con el frasco de 6 L dentro: **V_gas ≈ 54 L**. Mídelo, no lo supongas:
este número entra directo en el resultado final.

---

## 3. Las tres corridas

Siempre las tres, siempre en este orden, siempre con la misma caja y el mismo sellado.

### Corrida A — Línea base de fuga (sin reactor)

**Qué mide:** qué tan rápido se escapa el CO₂ de tu caja. Es la corrección que hace honesto todo
lo demás.

1. Caja vacía, solo el sensor adentro (y un objeto del mismo volumen que el reactor, para igualar
   `V_gas`; sirve una garrafa con agua).
2. Sube el CO₂ a ~1,500 ppm exhalando adentro por la abertura. No te pases de 3,000: fuera de los
   400–5,000 ppm el SCD4x pierde exactitud.
3. **Sella y registra 3 horas** a una muestra por minuto.
4. Ajusta `C(t) = C_amb + (C₀ − C_amb)·e^(−k·t)` → obtienes **k (1/h)**, la constante de fuga.

    Una caja bien sellada da k entre 0.1 y 0.5 /h. Si te sale k > 1 /h, séllala mejor:
    la fuga te va a dominar el resultado.

Repite A **cada vez que cambies el sellado**, y al menos una vez al mes: la cinta se despega.

### Corrida B — Control a oscuras (con reactor, luz apagada)

**Qué mide:** la respiración. Confirma que el sistema responde a la biología y no a un artefacto.

1. Reactor adentro, bomba encendida, **luz apagada**, caja cubierta con una cobija para que no
   entre nada de luz.
2. **Arranca cerca del ambiente** (~450–500 ppm), no elevado: así la fuga casi no estorba y la
   respiración se ve limpia.
3. Registra 2 horas.
4. **El CO₂ debe SUBIR.** Típico: +50 a +130 ppm/h.

Si en la oscuridad el CO₂ **no sube**, algo está mal: o la caja tiene una fuga enorme, o el cultivo
está muerto. No sigas a la corrida C hasta resolverlo.

### Corrida C — Con luz (la medición buena)

1. Reactor adentro, bomba encendida, **luz encendida** al mismo nivel de siempre.
2. Sube el CO₂ a ~1,200 ppm.
3. Registra hasta que baje de 600 ppm, o 2 horas, lo que ocurra primero.
   Con un reactor de 5 L sano, esa caída toma **40–70 minutos**.
4. Ajusta el modelo con **k fijada en el valor de la corrida A**:

       dC/dt = −k·(C − C_amb) − B

   donde **B** (ppm/h) es lo que se lleva la biología.

### Conversión a gramos

    g CO₂/hora = B [ppm/h] × 1e-6 × V_gas [L] × 1.49

    g CO₂/día  = g CO₂/hora × 24

> El **1.49** es la densidad del CO₂ a la presión de Guadalajara (83.9 kPa, 1,566 m). A nivel del
> mar sería 1.80. Usar 1.80 aquí **infla el resultado un 17 %**.
> Deducción completa en `00-fisica-y-expectativas.md` §2.

---

## 4. La trampa de la extrapolación

Este es el matiz que separa una medición honesta de una propaganda.

La corrida C mide la captura **a 600–1,200 ppm**, que es más de lo que hay en tu casa. La captura
depende de la concentración: a 450 ppm el cultivo captura bastante **menos** que a 1,200.

**No reportes el número de la cámara como si fuera el desempeño en tu casa.**

Para tener el dato aplicable, corre además una **corrida C a baja concentración**: arranca en
~700 ppm y déjala llegar a ~480. La pendiente es más chica y la corrección por fuga pesa más, pero
es el número que de verdad corresponde a un cuarto habitado.

Reporta los dos y di a qué concentración corresponde cada uno:

    Captura a 1,200 ppm: X g/día
    Captura a   600 ppm: Y g/día     ← este es el que aplica a tu casa
    (siempre Y < X)

---

## 5. Calibración cruzada, si usas dos sensores

Para medir entrada contra salida del burbujeo hacen falta dos sensores, y **el delta esperado es de
100–200 ppm mientras que la exactitud de cada sensor es de ±(50 ppm + 5 %)**. Sin corregir, el dato
no significa nada.

1. **Corre los dos sensores lado a lado, en el mismo aire, durante 1 hora.**
2. Calcula el offset medio: `offset = media(sensor_B) − media(sensor_A)`.
3. Réstalo en todas las mediciones posteriores. Repite la calibración cada semana.
4. **Trampa de agua obligatoria** antes del sensor de salida: el gas sale saturado y con aerosol
   alcalino. Sin trampa el sensor se arruina en días.

Aun así, el método de entrada/salida es **menos confiable** que el de cámara. Úsalo para ver
tendencias en tiempo real, no para el número que vas a defender.

---

## 6. Verificación gravimétrica — el segundo método independiente

Un solo método puede estar sistemáticamente mal y nunca te enterarías. Por eso el proyecto pide dos.

Durante 4 semanas:

1. Cosecha cada semana, filtra, enjuaga, seca a 60 °C a peso constante y **pesa**
   (`04-medio-y-cultivo-espirulina.md` §6).
2. Acumula los gramos secos.
3. Convierte: **`g CO₂ = g biomasa seca × 1.8`**.
4. Compara contra la integral de las corridas de cámara del mismo periodo.

**Criterio de éxito: que los dos métodos concuerden dentro del 25 %.**

Este método tiene una ventaja grande: mide el resultado **acumulado y real** durante semanas de
operación normal, no una hora en una caja. Y una desventaja: pierde la biomasa que se queda pegada
a las paredes o que pasa por la tela.

---

## 7. Cuando los dos métodos no concuerdan

| Situación | Sospecha primero |
|---|---|
| **Cámara >> gravimetría** | Fuga mal medida (la causa #1). Rehaz la corrida A. ¿Se despegó la cinta? ¿Cambiaste algo de la caja? |
| **Cámara >> gravimetría** | ¿Usaste 1.80 en vez de 1.49? Es exactamente un 17 % de sobreestimación |
| **Cámara >> gravimetría** | ¿Extrapolaste una corrida a 1,200 ppm al día completo? Ver §4 |
| **Gravimetría >> cámara** | Biomasa mal enjuagada: estás pesando sales del medio, no alga |
| **Gravimetría >> cámara** | Biomasa no seca a peso constante: estás pesando agua |
| **Ambos muy bajos** | El cultivo no está creciendo. Es un problema de cultivo, no de medición: ve a `05-operacion-mantenimiento.md` |

---

## 8. Cómo reportar el resultado

Un resultado sin sus condiciones no es un resultado:

    Reactor: 4.5 L, Arthrospira, tira LED 5050 6500 K a 16 h/día
    Cámara:  V_gas = 54 L, k_fuga = 0.31 /h (n=3, DE 0.04)
    Altitud: 1,566 m, densidad CO₂ = 1.49 g/L

    Captura medida (cámara, 600–1,200 ppm): 1.7 g CO₂/día  (n=3, DE 0.2)
    Captura medida (cámara, 480–700 ppm):   1.1 g CO₂/día  (n=3, DE 0.3)
    Captura medida (gravimetría, 4 semanas): 1.4 g CO₂/día promedio
    Concordancia entre métodos: 21 %  → dentro del criterio

    Equivalente: 0.11 % de lo que exhala una persona en un día.
    Consumo eléctrico del periodo: 0.63 kWh/día = 277 g CO₂/día emitidos.
    Balance neto: EMISOR de 275 g CO₂/día en modo LED.

Sí: el reporte honesto incluye el renglón que dice que en modo LED el aparato emite más de lo que
captura. Ese renglón es justamente la razón por la que el diseño manda el reactor a la ventana.
En modo solar el consumo eléctrico baja al de la bomba (~2 W = 0.05 kWh/día = 21 g CO₂/día) y el
balance puede acercarse a cero o cruzarlo.

---

## 9. Automatización

El firmware de la Fase 1 registra un renglón por minuto a la microSD. Para analizar una corrida:

    python analisis/analizar_log.py fuga    analisis/datos/corrida_A.csv --volumen 54
    python analisis/analizar_log.py camara  analisis/datos/corrida_C.csv --volumen 54 --k-fuga 0.31
    python analisis/analizar_log.py resumen analisis/datos/log_semana.csv

El script ajusta los modelos, aplica la densidad de 1.49 g/L, reporta g CO₂/día con su incertidumbre
y genera las gráficas. Ver [`../analisis/README.md`](../analisis/README.md).
