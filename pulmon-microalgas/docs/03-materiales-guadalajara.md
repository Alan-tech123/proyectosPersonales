# 03 — Materiales y proveedores en Guadalajara

Lista de compras por fase. **Precios estimados de septiembre de 2026, en pesos mexicanos.**
Direcciones y existencias cambian: háblales antes de cruzar la ciudad.

Resumen de lo que cuesta llegar hasta donde:

| Fase | Qué compras | Costo estimado |
|---|---|---|
| F0-A | Lo esencial para tener 5 L de cultivo vivo | **$1,150 – 1,550** |
| F0-B | Calentador, medidor de pH, báscula: lo que lo hace confiable | **+$800 – 1,500** |
| F1 | ESP32, sensor de CO₂, registro | **+$1,500 – 2,800** |
| F2 | Relés, GFCI, sonda de pH, control | **+$1,100 – 2,250** |
| F3 | Columna de acrílico de 20–40 L para el patio | **+$2,000 – 4,250** |
| | **Proyecto completo** | **$6,500 – 12,350** |

> Nota: esta cifra salió más alta que el estimado grueso del plan inicial ($1,200–1,800 para F0).
> Al desglosar pieza por pieza, el calentador, la báscula de 0.1 g y el medidor de pH son los que
> mueven la aguja. Por eso F0 está partida en A (arranca el cultivo) y B (lo hace medible).

---

## Fase 0-A — Lo esencial ($1,150 – 1,550)

| # | Artículo | Especificación | Precio | Dónde en GDL |
|---|---|---|---|---|
| 1 | **Cepa viva de espirulina** | Kit con cepa + nutrientes para 100 L + disco Secchi | $350–700 | Mercado Libre MX: "kit cultivo espirulina cepa viva". Ver §Cepa abajo |
| 2 | Recipiente 5–6 L | Vitrolero de vidrio de boca ancha | $150–280 | Cristalerías del Centro (Av. Juárez / calle Obregón), Mercado Libertad, Walmart |
| 3 | Bomba de aire | Doble salida, 3–4 L/min (Sobo SB-648, Hailea ACO-2203) | $180–350 | Acuarios del Mercado Libertad (sección mascotas), Petco, Mercado Libre |
| 4 | Manguera de aire | Silicón 4/6 mm, 3 m | $40–70 | Misma tienda de acuarios |
| 5 | Válvulas reguladoras + T | 2 de aguja + 1 conector T | $40–80 | Ídem |
| 6 | **Válvulas antirretorno** | 2 piezas. **No opcionales**, ver `07-seguridad.md` §5 | $30–60 | Ídem |
| 7 | Difusor | Piedra fina o barra de 15–20 cm, 2 piezas | $50–120 | Ídem |
| 8 | Tira LED | 5050, 6500 K, 5 m (~60–72 W) **+ fuente 12 V 5 A** | $180–350 | Steren (varias sucursales), Home Depot, Mercado Libre |
| 9 | Temporizador de enchufe | Mecánico de 24 h, o digital | $80–150 | Steren, Home Depot |
| 10 | Tiras de pH | Rango 8–11, resolución 0.5 | $80–150 | Farmacias, tiendas de acuarios, Mercado Libre |
| 11 | Tela de cosecha | Malla de 30–50 µm: malla serigráfica 180–230 hilos, tul fino o filtro de leche vegetal | $60–150 | Telas del Centro (Obregón), proveedores de serigrafía, Mercado Libre |
| 12 | Agua purificada | Garrafón de 20 L | $35–45 | Cualquier purificadora del barrio |
| 13 | Guantes de nitrilo + lentes | | $80–150 | Ferretería, Home Depot |
| 14 | Termómetro | De acuario, digital o de alcohol | $40–90 | Tienda de acuarios |

**Variante austera (~$950):** cambia el vitrolero de vidrio (#2) por dos garrafones PET de 5 L de
agua vacíos ($30), y la bomba de doble salida por una sencilla ($120). Funciona; el vidrio se
limpia mejor, no se raya y no se degrada con el UV si lo pones al sol.

---

## Fase 0-B — Lo que lo hace confiable (+$800 – 1,500)

| # | Artículo | Especificación | Precio | Dónde |
|---|---|---|---|---|
| 15 | **Calentador de acuario** | 25–50 W sumergible con termostato ajustable | $200–350 | Tienda de acuarios, Mercado Libre |
| 16 | **Medidor de pH de bolsillo** | Con calibración a 2 puntos y soluciones buffer 7 y 10 | $350–700 | [Hydro Environment](https://hydroenv.com.mx/) (también venden el 4-en-1 pH/EC/TDS/temp) |
| 17 | **Báscula 0.1 g** | Hasta 500 g o 1 kg. Necesaria para pesar nutrientes y para la gravimetría | $250–450 | Mercado Libre, Coppel |

---

## Fase 1 — Instrumentación (+$1,500 – 2,800)

| # | Artículo | Especificación | Precio | Dónde |
|---|---|---|---|---|
| 18 | **ESP32 DevKit V1** | 38 pines, ESP32-WROOM-32 | $150–280 | [UNIT Electronics sucursal GDL](https://uelectronics.com/tienda-de-electronica-guadalajara/), [HeTPro GDL](https://hetpro-store.com/tienda-componentes-electronicos-mexico/) |
| 19 | **Sensor de CO₂** | SCD41 o SCD40 (I²C) — **con compensación de altitud** | $650–1,200 | Mercado Libre, UNIT Electronics |
| 19b | *Alternativa* | [SCD30 en UNIT Electronics](https://uelectronics.com/producto/scd30-co2-sensor-de-calidad-del-aire/) | $900–1,300 | UNIT Electronics |
| 19c | *Evitar en GDL* | MH-Z19C — más barato ($450–650) pero **sin compensación de presión** | — | ver nota ⚠ abajo |
| 20 | Segundo sensor de CO₂ | Opcional: mide entrada contra salida del burbujeo. **Requiere trampa de agua (#27)** | $650–1,200 | Mismos proveedores que #19 |
| 21 | DS18B20 sumergible | Sonda de acero + resistencia de 4.7 kΩ | $70–150 | UNIT, HeTPro, Mercado Libre |
| 22 | BH1750 | Luxómetro I²C, para registrar la luz recibida | $70–150 | UNIT, HeTPro |
| 23 | Módulo microSD + tarjeta | 8–16 GB clase 10 | $120–250 | UNIT, HeTPro, Steren |
| 24 | Fuente 5 V 3 A + jack | | $100–180 | Steren |
| 25 | Protoboard, jumpers, perfboard, headers | | $150–250 | UNIT, HeTPro, Steren |
| 26 | Gabinete | Caja plástica, idealmente IP54 | $100–250 | Steren, ferretería |
| 27 | Trampa de agua | Frasco chico hermético + 2 conectores de manguera | $50 | Tienda de acuarios + ferretería |

> ⚠ **Por qué el sensor de CO₂ importa más aquí que en otras ciudades.** Guadalajara está a
> 1,566 m; la presión es 83.9 kPa contra los 101.3 del nivel del mar. Los sensores NDIR miden
> absorción óptica, que depende de la densidad de moléculas, así que **sin compensación de presión
> leen sistemáticamente bajo**. El SCD4x tiene `setSensorAltitude(1566)` (se guarda en EEPROM) y
> `setAmbientPressure()`; el SCD30 tiene `setAltitudeCompensation()`. El MH-Z19 no tiene ninguna
> de las dos. Como todo el proyecto se trata de medir bien, ahí sí vale la pena el sobreprecio.

---

## Fase 2 — Control (+$1,100 – 2,250)

| # | Artículo | Especificación | Precio | Dónde |
|---|---|---|---|---|
| 28 | Módulo de relés 4 canales | 5 V **con optoacoplador** | $90–200 | UNIT, HeTPro, Steren |
| 29 | **Contacto GFCI** | 15 A, con botones TEST/RESET | $350–650 | Home Depot |
| 30 | Caja de registro, clavijas, contactos, cable cal. 14/16, prensaestopas | | $250–450 | Ferretería, Home Depot |
| 31 | Sonda de pH E-201-C + módulo PH-4502C | Con buffers de calibración 4.00, 7.00 y 10.01 | $400–900 | Mercado Libre, Hydro Environment (buffers) |
| 32 | Fusible 2 A + portafusible | | $40 | Steren, ferretería |

> **Expectativa realista sobre la sonda de pH barata:** una E-201-C en un medio a pH 10 con 20 g/L
> de sales **deriva rápido**. Cuenta con recalibrarla cada semana y con reemplazarla en 6–12 meses.
> Sirve para ver tendencias y disparar alertas; para el dato que vas a registrar en la bitácora,
> usa el medidor de bolsillo (#16). El firmware trata la lectura de pH como *indicativa*, no como
> base para dosificar nada automáticamente.

---

## Fase 3 — Columna de 20–40 L al sol (+$2,000 – 4,250)

| # | Artículo | Especificación | Precio | Dónde en GDL |
|---|---|---|---|---|
| 33 | **Tubo de acrílico transparente** | Ø150 mm × 1 m, pared 3–5 mm | $700–1,600 | [Acrílicos Jessi](https://acrilicosjessi.com/) (GDL desde 1975, Jarauta 257), [Plásticos Edco](https://edco.com.mx/acrilico-y-policarbonato/) (fabricación en GDL), Productos Newton (Fermín Riestra 1557, Col. Moderna) |
| 34 | Tapas + sellador | Discos de acrílico o tapón PVC + silicón **para acuario** (sin fungicida) | $250–500 | Mismo proveedor + ferretería |
| 35 | Bomba de aire mayor | Hailea ACO-208 / 9720, 10–20 L/min | $500–1,000 | Acuarios, Mercado Libre |
| 36 | Estructura | PTR, madera tratada o tubo PVC de 2" | $300–700 | Ferretería, Home Depot |
| 37 | Válvula de cosecha | Llave de 1/2" + niple + empaques | $120–250 | Ferretería |
| 38 | Malla sombra 30 % | Para los golpes de calor de abril–mayo | $100–200 | Viveros, Home Depot, Hydro Environment |

---

## Nutrientes — ruta "desde cero" (la que escala)

El kit de Mercado Libre (#1) trae nutrientes para 100 L y es lo más práctico para arrancar. Cuando
pases a F3 y necesites cientos de litros, sale mucho más barato comprar los reactivos. Fórmula,
cantidades y procedimiento en [`04-medio-y-cultivo-espirulina.md`](04-medio-y-cultivo-espirulina.md).

| Reactivo | Dónde en Guadalajara |
|---|---|
| **Bicarbonato de sodio** (el de mayor consumo) | Abarrotes a granel del Mercado de Abastos; [DIQUISA](https://diquisa.com.mx/mercadito-de-quimicos/) menudeo, Libertad #32, Col. Centro |
| **Nitrato de sodio o de potasio** | [Químicos y Fertilizantes Márquez](https://www.quimicosyfertilizantesmarquezguadalajara.com/index.html); agroquímicos sobre Calz. Independencia y zona del Mercado de Abastos |
| **Fosfato dipotásico (K₂HPO₄)** | Droguerías/reactivos de GDL; alternativa agrícola: fosfato monoamónico (MAP) |
| **Sulfato de potasio / KCl** | Agroquímicos; el KCl también es la "sal light" del supermercado |
| **Sulfato de magnesio** | Sal de Epsom, cualquier farmacia |
| **Cloruro de calcio** | Droguerías; también se vende para deshumidificadores |
| **Sulfato ferroso** | Farmacia (tabletas de 200 mg, moler) o agroquímicos |
| **EDTA** | Droguerías/reactivos |
| **Micronutrientes** | 1 gota de solución hidropónica de [Hydro Environment](https://hydroenv.com.mx/) por cada 5 L |

---

## Directorio de proveedores

**Electrónica**
- [UNIT Electronics — sucursal Guadalajara](https://uelectronics.com/tienda-de-electronica-guadalajara/) — ESP32, sensores, SCD30; compra en línea con recolección en sucursal
- [HeTPro](https://hetpro-store.com/tienda-componentes-electronicos-mexico/) — componentes en Guadalajara, envíos a todo México; [sección ESP32](https://hetpro-store.com/esp32-es/)
- **Steren** — muchas sucursales en la ZMG: cable, fuentes, tira LED, temporizadores, gabinetes

**Acrílico y plásticos**
- [Acrílicos Jessi](https://acrilicosjessi.com/) — Jarauta 257 y otras direcciones, desde 1975
- [Plásticos Edco](https://edco.com.mx/acrilico-y-policarbonato/) — perfiles y tubo redondo, fabricación en GDL
- Productos Newton — Fermín Riestra 1557, Col. Moderna, C.P. 44190

**Químicos y fertilizantes**
- [Químicos y Fertilizantes Márquez](https://www.quimicosyfertilizantesmarquezguadalajara.com/index.html)
- [DIQUISA](https://diquisa.com.mx/mercadito-de-quimicos/) — menudeo y medio mayoreo, Libertad #32, Centro

**Hidroponía, medidores y micronutrientes**
- [Hydro Environment](https://hydroenv.com.mx/) — medidores de pH/EC, buffers, soluciones nutritivas, malla sombra

**Acuarismo** (bomba, difusores, manguera, calentador, antirretorno)
- Sección de mascotas del **Mercado Libertad (San Juan de Dios)** — la opción más barata
- **Petco** y acuarios de barrio; **Mercado Libre** para marcas específicas (Sobo, Hailea)

**Ferretería y eléctrico**
- **Home Depot** (varias sucursales) — GFCI, cable, cajas, estructura, malla sombra

---

## Cepa: de dónde sacar la espirulina

1. **Mercado Libre MX (recomendado para arrancar).** Kits con **cepa viva de *Arthrospira* en medio
   líquido (500 mL), nutrientes para 100 L y disco Secchi**, $350–700 con envío. Buscar
   *"kit cultivo espirulina cepa viva"*. Verifica que indique la especie (*A. platensis* o
   *A. maxima*) y que el envío sea rápido: la cepa viaja viva.
2. **Academia local, la mejor opción si quieres cepa identificada.** En Guadalajara vale la pena
   preguntar en el **CIATEJ** y en **CUCBA / CUCEI de la UdeG**: los laboratorios de ficología y
   biotecnología suelen tener cepoteca y a veces comparten inóculo con proyectos serios. Escribe
   explicando el proyecto; es gratis preguntar y te llevas trazabilidad de la cepa.
3. **Lo que NO funciona:** las cápsulas o el polvo de espirulina de la tienda naturista están
   muertos, secados a alta temperatura. No germinan, no revive nada. Es dinero tirado.

**Al recibir la cepa:** no la vuelques en medio frío. Procedimiento de aclimatación en
[`04-medio-y-cultivo-espirulina.md`](04-medio-y-cultivo-espirulina.md) §5.
