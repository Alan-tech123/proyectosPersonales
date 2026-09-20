# Firmware — ESP32

Monitoreo y control del reactor: lee sensores, decide luz / bomba / calentador con
enclavamientos de seguridad, registra un CSV a microSD y sirve un dashboard local.

**Principio de diseño: el control es local.** El WiFi, el servidor web y la
microSD son accesorios. Si se cae la red o se sale la tarjeta, el calentador y la
bomba se siguen decidiendo igual. Perder la conexión nunca apaga el cultivo.

---

## Arrancar

    cp src/config.h.example src/config.h     # WiFi, pines, calibración del pH
    pio run -e esp32dev -t upload            # firmware
    pio run -e esp32dev -t uploadfs          # dashboard a LittleFS

Luego `http://pulmon.local/` o la IP que imprime el monitor serie a 115200 baudios.

**`src/config.h` está en `.gitignore`**: ahí van credenciales y la calibración de
tu sonda, y no deben acabar en el repositorio.

---

## Probar la lógica sin tener el ESP32

`src/control.cpp` es **C++ puro, sin `Arduino.h`**, a propósito: así cada caso
peligroso se puede provocar en una prueba, en la computadora, antes de que haya un
calentador de 50 W metido en agua.

    make -C test/test_control      # con g++, sin instalar PlatformIO
    pio test -e native             # con PlatformIO

49 verificaciones, entre ellas:

- el calentador **no** enciende con lectura de temperatura inválida,
- **ni** con una lectura más vieja que el límite (sensor congelado),
- **ni** con la bomba apagada,
- corta exactamente en 38 °C y el corte gana sobre la histéresis,
- la banda de histéresis no hace castañear el relé,
- el fotoperiodo funciona **cruzando la medianoche** (encender 22:00, apagar 06:00),
- pH por debajo de 8.5 levanta alarma, y un pH inválido **no** la levanta.

---

## Estructura

| Archivo | Qué hace |
|---|---|
| `src/control.{h,cpp}` | **Funciones puras** de decisión. Sin I/O, sin hardware. El corazón |
| `src/sensors.{h,cpp}` | SCD4x ×2, DS18B20, BH1750, pH. Validez y antigüedad por lectura |
| `src/actuators.{h,cpp}` | Relés con tiempo mínimo de conmutación; todos apagados al arrancar |
| `src/logger.{h,cpp}` | CSV a microSD en el formato que lee `analisis/analizar_log.py` |
| `src/webserver.{h,cpp}` | `/api/state`, `/api/history.csv`, dashboard desde LittleFS |
| `src/main.cpp` | Planificador cooperativo con `millis()`, watchdog, sin `delay()` |
| `data/index.html` | Dashboard: tarjetas de valor actual y dos gráficas |

---

## Decisiones que vale la pena conocer

**Una lectura inválida no es un cero.** Cada medición viaja en un `Lectura` con
bandera de validez y antigüedad. Un sensor desconectado devuelve `valida=false`,
porque un cero se parece demasiado a "hace mucho frío" y dejaría el calentador
encendido para siempre.

**El calentador solo enciende con la bomba corriendo.** Sin circulación, el agua
junto al resistivo hierve localmente aunque el termostato lea 28 °C.

**Dos buses I²C por hardware.** El SCD4x tiene dirección fija 0x62: dos no caben
en el mismo bus. `Wire` en GPIO21/22, `Wire1` en GPIO32/33, sin multiplexor.
Detalle en [`../../hardware/conexiones.md`](../../hardware/conexiones.md).

**Altitud fija en 1,566 m.** El SCD4x mide absorción óptica y a 83.9 kPa hay menos
moléculas por litro; sin `setSensorAltitude()` lee sistemáticamente bajo. Por eso
el proyecto prefiere SCD4x/SCD30 sobre MH-Z19, que no compensa presión.

**El pH es indicativo, no accionable.** Una sonda E-201-C en medio alcalino con
20 g/L de sales deriva rápido. El firmware la usa para alarmas y tendencias, y
**nunca** para dosificar nada.

**Versiones de librería fijas** en `platformio.ini`. Si alguna cambia su API, el
lugar donde buscar es `src/sensors.cpp`.

---

## API

| Ruta | Método | Qué hace |
|---|---|---|
| `/` | GET | Dashboard |
| `/api/state` | GET | Estado completo en JSON. Las lecturas inválidas salen `null` |
| `/api/history.csv` | GET | Descarga la bitácora de la microSD |
| `/api/calibrar` | POST | Calibración cruzada de los dos sensores de CO₂ (`?segundos=3600`) |
| `/api/mantenimiento` | POST | Alterna el modo mantenimiento (permite parar la bomba, con tope de 2 h) |

---

## Estado de verificación

| Qué | Cómo |
|---|---|
| Lógica de control | **49 pruebas pasan** con g++ 13.3 |
| Dashboard | **Renderizado y revisado** en tema claro y oscuro, sin errores de consola; paleta validada para daltonismo y contraste |
| Compilación para ESP32 | **Sin verificar**: requiere PlatformIO y el toolchain Xtensa |
| Prueba en hardware real | **Sin verificar**: requiere el equipo armado |

Las dos últimas son tuyas. Lo primero que va a salir mal, si sale, son las
versiones de librería y los pines: revisa `platformio.ini` y `config.h` antes de
pelearte con el código.
