# 05 — Operación y mantenimiento

---

## 1. Calendario

### Diario (2 minutos)

| Revisa | Normal | Actúa si |
|---|---|---|
| **Color** | Verde franco, uniforme | Amarillea, palidece o vira a oliva → tabla §4 |
| **Temperatura** | 32–35 °C | Fuera de 20–38 °C |
| **Burbujeo** | Parejo en los dos difusores | Un difusor flojo → limpia o reemplaza |
| **Nivel** | Marca de 4.5 L | Bajó → repón **solo agua purificada** |
| **Olor** | A alga, a mar, a pasto | Pútrido o a amoniaco fuerte → alarma |
| **Paredes** | Limpias | Biopelícula adherida → talla |

### Semanal (20 minutos)

- **pH con el medidor de bolsillo** (las tiras son para el diario; el medidor es el dato que se
  registra). Debe estar entre 9.5 y 10.5.
- **Densidad con el disco Secchi** — §2.
- **Limpia los difusores**: se tapan con sales y biopelícula. Sácalos, cepíllalos, remójalos
  10 min en vinagre blanco, enjuaga muy bien.
- **Talla las paredes** con una esponja limpia dedicada solo a esto.
- **Vacía y tapa la trampa de agua.**
- **Revisa todo recipiente auxiliar** por agua parada (mosquitos, `07-seguridad.md`).
- **Cosecha** si el Secchi está en 3–5 cm.

### Mensual (45 minutos)

- **Calibra el medidor de pH** a 2 puntos (buffers 7.00 y 10.01). Sin calibrar, el dato no existe.
- **Prueba el botón TEST del GFCI.**
- Revisa mangueras: se endurecen y se agrietan con el UV. Cámbialas si están rígidas.
- **Refresca la cepa de respaldo** (cada 2 meses): tira la mitad, completa con medio nuevo.
- Revisa el EC si tienes medidor: por encima de ~28 mS/cm, diluye.
- Descarga el CSV de la microSD y córrelo por `analisis/analizar_log.py`.

---

## 2. Medición con disco Secchi

Es la forma barata y estándar de medir densidad. El disco viene en los kits comerciales; también
se hace con un disco blanco de PVC de 3 cm atado a una regla.

**Procedimiento:** con el burbujeo **apagado 30 segundos** (para que no engañen las burbujas),
baja el disco despacio y anota la profundidad a la que **deja de verse**. Siempre a la misma hora
y con la misma luz, porque la lectura depende de la iluminación.

| Secchi | Densidad aproximada | Qué hacer |
|---|---|---|
| > 15 cm | Muy diluido | Espera; revisa luz y temperatura |
| 8–15 cm | Creciendo | Nada |
| 5–8 cm | Buena densidad | Nada |
| **3–5 cm** | **Listo** | **Cosecha 20–30 %** |
| < 2 cm | Demasiado denso | Cosecha ya: se está autosombreando y respirando su propia biomasa |

Un Secchi que **no baja en dos semanas** es el síntoma de que algo está mal, aunque el cultivo se
vea bien. Empieza por luz y temperatura.

---

## 3. El año en Guadalajara

| Temporada | Qué pasa | Qué hacer |
|---|---|---|
| **Nov–Feb** | Noches de 10–14 °C; el interior baja a 15–18 °C | El calentador trabaja de verdad. Aísla el frasco por el lado que no recibe luz (hielo seco de unicel, cartón). Considera modo LED |
| **Mar–May** | **El riesgo del año.** Sol intenso, seco, el frasco al sol pasa de 40 °C en una tarde | Malla sombra 30 %, sombra parcial en horas pico, botella congelada al lado. **Vigila la temperatura todos los días** |
| **Jun–Oct** | Lluvias: cielo nublado, menos luz, más humedad | La productividad cae. Complementa con LED en los días nublados. Cuida que no entre agua de lluvia al reactor |
| **Todo el año** | Altitud 1,566 m: más UV que a nivel del mar | El UV degrada mangueras, PET y acrílico. Revisa y reemplaza; el vidrio no se degrada |

---

## 4. Tabla de fallas

| Síntoma | Causa más probable | Qué hacer |
|---|---|---|
| **Se aclara / palidece** | Poca luz, o exceso de luz (fotoinhibición), o falta de nitrógeno | Mide el lux. Si < 8,000 acerca la luz; si > 20,000 aléjala. Si la luz está bien, faltan nutrientes: agrega nitrato |
| **Amarillea** | Falta de nitrógeno o de hierro | Agrega nitrato de sodio (0.5 g/L) y 1 mL/L de madre de hierro. Verifica que la madre no esté oxidada |
| **Vira a verde oliva o café** | Contaminación por otras algas, o cultivo viejo | Revisa pH. Si bajó de 9.5, sube con carbonato. Si no se recupera en una semana, desecha y arranca de la cepa de respaldo |
| **Olor pútrido o a amoniaco** | Contaminación bacteriana, sobrealimentación con nitrato | **Desecha.** No intentes rescatarlo pasando el inóculo. Ver `07-seguridad.md` §3 |
| **pH cae por debajo de 8.5** | **Contaminación bacteriana** — señal temprana más confiable | Vigila 24 h. Si sigue bajando, desecha. Si se estabiliza, sube con carbonato de sodio |
| **pH sube por encima de 11** | Cultivo muy activo que ya agotó el bicarbonato | Agrega bicarbonato (2–4 g/L). Es *buena* señal: está capturando mucho carbono |
| **Espuma persistente que no se rompe** | Exceso de aire, o células lisadas (cultivo muriendo) | Baja el caudal. Si además el color es malo, es lo segundo |
| **Se pega a las paredes** | Biopelícula, agitación insuficiente | Talla. Sube el caudal. Revisa que no haya zona muerta entre los difusores |
| **Sedimenta en el fondo** | Agitación insuficiente, o difusor tapado | Limpia difusores, sube el caudal, reacomoda para que no queden esquinas quietas |
| **Precipitado blanco en el fondo** | Carbonato de calcio: usaste agua dura o mezclaste mal el medio | Cosmético, no lo mata. Al rehacer el medio usa agua purificada y el método de dos soluciones |
| **No crece, todo lo demás normal** | Temperatura baja | Mide. Por debajo de 22 °C la espirulina apenas se mueve |
| **Crecía y se detuvo en seco** | Nutrientes agotados, o sales concentradas por reponer mal | Cosecha y repón con **medio nuevo**, no con agua. Revisa el EC |
| **Larvas o mosquitos alrededor** | Agua parada en la trampa o en un recipiente auxiliar | Vacía y tapa todo. **Esto sí es urgente en GDL** |

---

## 5. Cuándo tirar todo y empezar de nuevo

Hay tres señales en las que rescatar cuesta más que reiniciar:

1. **Olor pútrido.**
2. **pH por debajo de 8.5 que sigue bajando 24 h después de ajustarlo.**
3. **Natas superficiales verde azulado oscuro o espuma que no se rompe**, junto con cambio de olor.

Procedimiento: neutralizar el medio a pH 7–8 con vinagre, desechar, lavar con agua y jabón,
desinfectar con cloro al 1 % durante 30 min, enjuagar hasta que no huela, y reinocular **desde la
cepa de respaldo** (`04-medio-y-cultivo-espirulina.md` §7), nunca desde el cultivo contaminado.

---

## 6. Ausencias

| Cuánto | Qué hacer |
|---|---|
| **Fin de semana** | Nada. Deja bomba y temporizador corriendo |
| **1 semana** | Cosecha antes de irte (un cultivo denso desatendido se autosombrea y muere). Baja el fotoperiodo a 10 h |
| **2+ semanas** | Pasa a modo latente: apaga calentador y luz, deja solo un burbujeo mínimo, ponlo en luz indirecta. Al volver, sube parámetros **gradualmente** durante 3 días |
| **Corte de luz prolongado** | El cultivo aguanta ~48 h sin agitación ni luz. Al volver la corriente, verifica primero que **no se haya inundado la bomba por sifón** antes de encender nada |
