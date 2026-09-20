# Conexiones

ESP32 DevKit V1 (ESP32-WROOM-32, 38 pines). Todos los pines se configuran en
`firmware/pulmon-esp32/src/config.h`.

> **Antes de conectar nada de 127 V, lee [`../docs/07-seguridad.md`](../docs/07-seguridad.md).**
> El medio tiene ~20 g/L de sales disueltas: conduce mucho mejor que el agua de
> la llave, y una fuga a tierra aquí no es teórica.

---

## Tabla de pines

| Pin | Función | Notas |
|---|---|---|
| **GPIO21** | I²C bus 0 — SDA | SCD4x de entrada (0x62) + BH1750 (0x23) |
| **GPIO22** | I²C bus 0 — SCL | |
| **GPIO32** | I²C bus 1 — SDA | SCD4x de salida, solo si `USAR_CO2_SALIDA` |
| **GPIO33** | I²C bus 1 — SCL | |
| **GPIO4** | DS18B20 (1-Wire) | **Resistencia de 4.7 kΩ entre el dato y 3.3 V** |
| **GPIO34** | pH (analógico) | Solo entrada, sin pull-up. Ver la trampa del ADC2 abajo |
| **GPIO25** | Relé de luz | |
| **GPIO26** | Relé de bomba | |
| **GPIO27** | Relé de calentador | |
| **GPIO5** | microSD — CS | |
| **GPIO18 / 19 / 23** | microSD — SCK / MISO / MOSI | SPI por hardware |

---

## Por qué dos buses I²C

El SCD4x tiene la dirección **0x62 fija de fábrica**: no hay puente ni pin de
selección para cambiarla. Dos sensores en el mismo bus se pisan.

Hay dos salidas: un multiplexor TCA9548A, o usar los **dos controladores I²C que
el ESP32 ya trae por hardware**. Lo segundo no cuesta nada:

    Wire   -> GPIO21/22   SCD4x de entrada (aire del cuarto) + BH1750
    Wire1  -> GPIO32/33   SCD4x de salida (después del burbujeo)

El BH1750 vive en 0x23, así que convive sin problema con el SCD4x en el bus 0.

Los dos sensores de CO₂ necesitan **calibración cruzada** antes de que su
diferencia signifique algo: el delta esperado es de 100–200 ppm y la exactitud de
cada uno es de ±(50 ppm + 5 %). Procedimiento en
[`../docs/06-protocolo-medicion-co2.md`](../docs/06-protocolo-medicion-co2.md) §5;
el firmware lo automatiza con `POST /api/calibrar`.

**El sensor de salida no se conecta sin su trampa de agua.** El gas sale saturado
de humedad y con aerosol alcalino; sin trampa el sensor se arruina en días.

---

## La trampa del ADC2 en el ESP32

**Los pines del ADC2 dejan de funcionar cuando el WiFi está encendido.** Es una
limitación del silicio, no un error de programación, y manda a mucha gente a
depurar su sonda de pH durante horas.

    ADC2 (NO usar con WiFi):  GPIO 0, 2, 4, 12, 13, 14, 15, 25, 26, 27
    ADC1 (sí sirven):         GPIO 32, 33, 34, 35, 36, 39

Por eso el pH va en **GPIO34**. Además, los pines 34–39 son **solo entrada** y no
tienen resistencias internas de pull-up ni pull-down, que es justo lo que quieres
para no cargar la salida del módulo de pH.

GPIO4, 25, 26 y 27 sí aparecen aquí, pero usados como **salidas digitales** para
los relés, y en ese modo el ADC2 no estorba.

El firmware usa `analogReadMilliVolts()`, que aplica la curva de calibración de
fábrica del chip: bastante mejor que convertir a mano desde `analogRead()`.

---

## DS18B20

    DS18B20          ESP32
    ───────          ─────
    rojo   (VDD) ──► 3.3 V
    negro  (GND) ──► GND
    amarillo(DQ) ──► GPIO4
                      │
                      └── resistencia de 4.7 kΩ ──► 3.3 V

Sin la resistencia de pull-up, el bus 1-Wire no funciona: la librería reporta
cero dispositivos y el firmware marca la lectura como inválida (que es lo
correcto, pero no es lo que quieres). Muchas sondas encapsuladas en acero ya la
traen dentro del conector: revisa antes de poner otra.

El firmware descarta **−127 °C** (código de "desconectado" de la librería) y
**85 °C** (valor de arranque en frío del propio chip, que no es una temperatura
real). En ambos casos la lectura queda inválida y el calentador **no enciende**.

---

## Relés y los 127 V

    ESP32 GPIO25/26/27 ──► IN1/IN2/IN3 del módulo de relés
    Fuente 5 V aparte  ──► VCC y GND del módulo
    NO compartir la fuente del ESP32: la bobina del relé mete ruido al 3.3 V

Casi todos los módulos chinos son **activos en bajo** (el pin en LOW cierra el
contacto). Si el tuyo es al revés, cambia `RELES_ACTIVO_BAJO` en `config.h`.

Del lado de los 127 V:

    Contacto GFCI ──► fusible 2 A ──► común de los 3 relés
                                       │
                          ┌────────────┼────────────┐
                       NO rele 1    NO rele 2    NO rele 3
                          │            │            │
                        tira LED     bomba      calentador

- Cable calibre **14 o 16**, con terminales atornilladas. Nada de cable de
  protoboard para 127 V.
- La parte de 127 V va **físicamente separada** de la de 5 V dentro de la caja, y
  la caja va cerrada, montada en la pared y **por encima del nivel del agua**.
- Prensaestopas en cada entrada de cable.
- Lazo de goteo en todos los cables antes de llegar al contacto.

El firmware hace su parte: los relés **arrancan apagados**, respetan tiempos
mínimos de conmutación (30 s el calentador) y el calentador **solo enciende si la
bomba está corriendo**. Pero el firmware no te protege de un corto: eso es el GFCI.

---

## Alimentación

| Qué | Cuánto |
|---|---|
| ESP32 + sensores | fuente de 5 V 1 A por el USB o por el pin VIN |
| Módulo de relés | fuente de 5 V 1 A **independiente** |
| Tira LED | fuente de 12 V 5 A, conmutada por el relé 1 |
| Bomba y calentador | 127 V directo, conmutados por los relés 2 y 3 |

Los GND del ESP32 y del módulo de relés se unen en un solo punto (el módulo trae
optoacopladores, pero necesita la referencia común para la señal).

---

## Orden de encendido la primera vez

1. **Solo el ESP32**, sin relés ni sensores. Graba el firmware y confirma que el
   monitor serie a 115200 baudios imprime `[setup] listo`.
2. Conecta los **sensores** y verifica en `http://pulmon.local/api/state` que cada
   uno reporta `"ok": true`. Un sensor que no responde sale `null`, no cero.
3. Conecta el **módulo de relés sin carga de 127 V** y comprueba que los tres
   arrancan apagados y que conmutan cuando toca.
4. Hasta entonces, conecta las cargas: primero la luz, luego la bomba, y **al
   final el calentador**, ya con el reactor lleno y el calentador sumergido.

Saltarse el orden es como se truenan los calentadores.

---

## Verificar la lógica antes de tocar el hardware

`src/control.cpp` es C++ puro, sin `Arduino.h`, justo para poder probarlo en la
computadora:

    cd firmware/pulmon-esp32
    make -C test/test_control      # con g++, sin instalar PlatformIO
    pio test -e native             # con PlatformIO

Cubre los enclavamientos del calentador (sensor inválido, lectura rancia, bomba
parada, corte a 38 °C), la histéresis, el fotoperiodo con cruce de medianoche y
las alarmas.
