# Análisis de los registros

`analizar_log.py` convierte los CSV del reactor en gramos de CO₂ capturados por día.

**No necesitas instalar nada.** El script usa solo la biblioteca estándar de Python 3.8+.
Si tienes matplotlib las gráficas salen en PNG; si no, el script genera un SVG por su cuenta.

---

## Los cuatro subcomandos

### `ejemplo` — genera datos sintéticos de verificación

    python3 analizar_log.py ejemplo

Escribe tres archivos en `datos/` con **parámetros conocidos**, para comprobar que el script
mide bien antes de confiarle datos reales:

| Archivo | Qué contiene |
|---|---|
| `ejemplo_fuga.csv` | Decaimiento con constante de fuga real **k = 0.3000 /h** |
| `ejemplo_camara.csv` | Fuga + captura real de **1.60 g CO₂/día** (V = 54 L) |
| `ejemplo.csv` | 24 h de registro en el formato que genera el firmware |

Llevan ruido gaussiano de 8 ppm y cuantización a enteros, como un SCD41 real. La semilla es fija:
los números son reproducibles.

### `fuga` — Corrida A del protocolo

    python3 analizar_log.py fuga datos/ejemplo_fuga.csv

Ajusta `C(t) = C_amb + (C₀ − C_amb)·e^(−k·t)` y devuelve **k**, la constante de fuga de tu cámara.
Este número es la corrección sin la cual todo lo demás es fantasía.

### `camara` — Corrida C, la medición buena

    python3 analizar_log.py camara datos/ejemplo_camara.csv --volumen 54 --k-fuga 0.3008

Ajusta `dC/dt = −k·(C − C_amb) − B` con **k fija** y devuelve la captura en g CO₂/día.

Opciones útiles:

    --ventana 480:700     analiza solo ese tramo de ppm (para el número que sí aplica a tu casa)
    --ambiente 420        CO₂ ambiente en ppm
    --grafica salida.svg  genera la gráfica

### `resumen` — estadísticas de un registro largo

    python3 analizar_log.py resumen datos/ejemplo.csv

Mínimos, medias y máximos, porcentaje de tiempo con cada relé encendido, porcentaje de mediciones
fuera del rango 28–36 °C, y avisos si el pH bajó de 8.5.

---

## Verificación del script

Con los sintéticos de `ejemplo`, el script debe recuperar los valores reales:

| Parámetro | Valor real | Recuperado | Error |
|---|---|---|---|
| Constante de fuga k | 0.3000 /h | 0.3008 /h | 0.3 % |
| Captura de CO₂ | 1.60 g/día | 1.61 g/día | **0.6 %** |

Repite esta comprobación después de cualquier cambio al script.

---

## Detalles que importan

**Densidad del CO₂ = 1.49 g/L, no 1.80.** Guadalajara está a 1,566 m (83.9 kPa). Usar el valor de
nivel del mar infla el resultado un 17 %. El script lo reporta explícitamente en cada corrida.

**El ajuste es exacto, no iterativo.** El modelo de la cámara es lineal en sus dos parámetros
(`C − C_amb = a·u − b·(1−u)` con `u = e^{−kt}`), así que se resuelve con las ecuaciones normales
en vez de optimización numérica. Por eso no hace falta scipy y no hay riesgo de que no converja.

**Columnas.** El script busca las columnas por nombre: cualquiera que contenga `co2` o `ppm` para
la concentración, y `timestamp`, `tiempo`, `fecha`, `hora` o `time` para el tiempo. Acepta marcas
ISO 8601, `YYYY-MM-DD HH:MM:SS` o segundos desde epoch. Los renglones ilegibles se descartan y se
reporta cuántos.

---

## Protocolo

El procedimiento experimental completo —cómo sellar la cámara, en qué orden correr las tres
pruebas, y la trampa de extrapolar una medición a 1,200 ppm al aire de tu casa— está en
[`../docs/06-protocolo-medicion-co2.md`](../docs/06-protocolo-medicion-co2.md).
