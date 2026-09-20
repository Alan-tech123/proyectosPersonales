# 02 — Diseño Fase 3: columna de 20 L al sol

Esta es la fase donde el proyecto por fin apunta a su objetivo. Las fases 0 a 2
existen para llegar aquí sabiendo lo que haces; esta es la que de verdad captura
CO₂, porque **usa el sol y no la red eléctrica**.

> **No empieces por aquí.** Requisito para entrar: tres semanas seguidas de
> cultivo vivo en el frasco de 5 L, con pH documentado entre 9.5 y 10.5.

---

## 1. Por qué al sol, y no un frasco más grande adentro

De `00-fisica-y-expectativas.md` §5, el renglón que decide todo:

| | Interior con LED | **Patio o ventana, con sol** |
|---|---|---|
| Energía | 0.63 kWh/día | 0 |
| CO₂ emitido por la red | ~277 g/día | 0 |
| CO₂ fijado | ~2.3 g/día | ~4 g/día (más área) |
| **Balance** | **emisor de 275 g/día** | **captura neta** |

Un fotobiorreactor iluminado con LED de pared **emite del orden de 120 veces más
CO₂ del que captura**. No es un defecto de este diseño: le pasa a todos. La única
configuración en la que el aparato hace lo que promete es con luz solar, y
Guadalajara tiene 5.5–6.5 kWh/m²/día, de las mejores de México.

En modo solar el único consumo es la bomba: ~2 W = 0.05 kWh/día ≈ 21 g CO₂/día
emitidos. Con 4 g/día capturados **el balance sigue siendo negativo**, pero ya es
del mismo orden de magnitud, y se cruza con dos o tres columnas en paralelo
alimentadas por una sola bomba.

---

## 2. Geometría

Tubo de acrílico transparente, Ø150 mm de diámetro exterior, 1 m de alto:

    Volumen geométrico = π × (0.075 m)² × 1.00 m = 17.7 L
    Llenado a 0.90 m   = 15.9 L  ← volumen de trabajo
    Cámara de aire     = 1.8 L   ← la espuma necesita a dónde ir

| Parámetro | Valor |
|---|---|
| Volumen de trabajo | **16 L** |
| Área iluminada proyectada | **0.15 m²** |
| Producción esperada al sol | 2.3 g biomasa/día |
| **CO₂ capturado esperado** | **~4 g/día** (0.4 % de una persona) |
| Caudal de aire | 8–16 L/min (0.5–1 VVM) |

### Acrílico, no policarbonato

A 1,566 m de altitud llega bastante más UV que a nivel del mar.

- **Acrílico (PMMA):** estable al UV, no amarillea. Es el correcto.
- **Policarbonato:** se ve igual en la tienda y amarillea en uno o dos años a la
  intemperie.
- **PET (garrafones):** barato, pero se opaca y se vuelve quebradizo.

Pide "tubo de acrílico transparente colado" y confirma el material. Ver
proveedores en [`03-materiales-guadalajara.md`](03-materiales-guadalajara.md) §Fase 3.

### La columna rinde menos por litro que una cubeta

Una cubeta ancha de 16 L presentaría más superficie al sol y produciría más. La
columna se elige por otras razones:

1. **Menos evaporación** (boca chica), que en el estiaje de Guadalajara importa.
2. **Mejor transferencia de CO₂**: 90 cm de columna de agua dan mucho más tiempo
   de contacto a la burbuja que 20 cm de cubeta.
3. **Menos contaminación**: cae menos polvo, menos insectos, menos hojas.
4. Ocupa poco piso y es fácil de poner en el lugar más soleado.

Si el único objetivo fuera capturar el máximo por peso gastado, la respuesta
serían cubetas anchas tapadas con plástico transparente. La columna es el
compromiso entre rendimiento, mantenimiento y que sea algo con lo que quieras
vivir.

---

## 3. Armado

### Base

Lo que más falla es el sellado del fondo: 16 L pesan 16 kg y la presión en el
fondo de 90 cm de columna es real.

Dos opciones, de menos a más confiable:

1. **Tapón de PVC de 6"** pegado con **silicón para acuario** (el de uso general
   trae fungicida y mata el cultivo). Cordón generoso por dentro y por fuera,
   72 h de curado, y prueba con agua sola 48 h antes de meter medio.
2. **Disco de acrílico soldado** con cemento de acrílico por el mismo proveedor
   que te vendió el tubo. Más caro, no se despega nunca.

**Prueba de fugas obligatoria: llena con agua sola y déjala 48 h sobre un piso
seco.** Descubrir la fuga con 16 L de medio adentro cuesta el medio, la cepa y el
día.

### Difusor y aire

- Difusor de barra o anillo en el fondo, **centrado**.
- Bomba de 10–20 L/min (Hailea ACO-208 o similar), montada **por encima** de la
  columna.
- **Válvula antirretorno** en la línea, arriba del nivel del agua. Con 90 cm de
  columna, el sifón al apagarse la bomba es mucho más fuerte que en el frasco de
  5 L: aquí no es opcional ni en broma.
- Válvula de aguja para regular: empieza en 8 L/min y sube si ves que el cultivo
  se asienta en el fondo.

### Cosecha

Llave de 1/2" con niple a unos 10 cm del fondo. **No la pongas hasta abajo**: ahí
se junta el sedimento y vas a cosechar lodo.

### Estructura

Tres patas o un marco que abrace la columna a media altura, anclado a la pared o
con base ancha. Una columna de 1 m con 16 kg de agua se cae con un empujón, y si
está en el patio, con el viento de una tormenta de julio.

### Tapa

Tapa holgada, que deje salir el aire. Una tapa hermética convierte la columna en
un recipiente a presión. Malla de mosquitero en la salida: mantiene fuera insectos
y polvo sin cerrar el paso del aire.

---

## 4. El sol en Guadalajara, mes por mes

**El riesgo no es el frío: es el sobrecalentamiento.** 16 L de agua tras acrílico
transparente a pleno sol de mayo pasan de 40 °C, y a 40 °C la espirulina muere.

| Temporada | Qué hacer |
|---|---|
| **Nov–Feb** | Sol directo todo el día. Noches frías: la inercia térmica de 16 L ayuda, pero si baja de 15 °C considera calentador o mover a interior |
| **Mar–May** | **Malla sombra del 30 % obligatoria.** Vigila la temperatura a diario. Sol de la mañana y sombra de 13:00 a 17:00 |
| **Jun–Oct** | Lluvias: menos luz, la producción cae. Verifica que no entre agua de lluvia (diluye el medio y baja el pH) |

### Aclimatación al sol

Un cultivo criado con LED **se blanquea en una tarde** si lo pones a sol pleno de
golpe. Una semana de transición:

| Días | Exposición |
|---|---|
| 1–2 | Sombra brillante, sin sol directo |
| 3–4 | Sol directo solo de 8:00 a 10:00 |
| 5–6 | Sol directo de 8:00 a 12:00 |
| 7+ | Régimen normal, siempre con malla sombra en marzo–mayo |

---

## 5. Limpieza

El punto débil de la columna: es difícil de lavar por dentro. Resuélvelo al
armarla, no después.

- **Tapa superior removible**, de 12 cm o más, por donde entre un cepillo de
  botella en una varilla.
- Talla las paredes **cada semana**. La biopelícula que se forma bloquea la luz, y
  como la luz es lo que limita todo el sistema, una pared sucia cuesta producción
  directa.
- Una esponja atada a un cordel, que subes y bajas, funciona sorprendentemente
  bien para el mantenimiento semanal.

---

## 6. Escalar a varias columnas

Aquí es donde los números empiezan a verse decentes, porque **una sola bomba
alimenta varias columnas**:

| Columnas | Área | CO₂/día | % de 1 persona | Energía |
|---|---|---|---|---|
| 1 | 0.15 m² | 4 g | 0.4 % | 2 W |
| 4 | 0.6 m² | 16 g | 1.6 % | 6 W |
| 10 | 1.5 m² | 40 g | 4 % | 12 W |
| 25 | 3.7 m² | 100 g | **10 %** | 25 W |

Con 4 columnas y una bomba de 20 L/min, el consumo es de ~6 W (0.14 kWh/día =
63 g CO₂/día emitidos) contra 16 g capturados: **todavía emisor neto**. El cruce
llega alrededor de **10 columnas**, donde la bomba se amortiza entre más volumen.

Ese es el número honesto que este proyecto puede darte, y solo lo puedes afirmar
si mediste: protocolo en
[`06-protocolo-medicion-co2.md`](06-protocolo-medicion-co2.md).

Y el recordatorio que no cambia: **compensar a una sola persona pide ~37 m² de
algas al sol**, cosechadas todos los días. Una azotea completa.

---

## 7. Lista de armado

- [ ] Prueba de fugas con agua sola, 48 h
- [ ] Silicón **para acuario**, sin fungicida, 72 h de curado
- [ ] Válvula antirretorno arriba del nivel del agua
- [ ] Bomba montada por encima de la columna
- [ ] Llave de cosecha a 10 cm del fondo, no hasta abajo
- [ ] Estructura anclada; probada con un empujón
- [ ] Tapa holgada con mosquitero
- [ ] Tapa superior removible, para que entre el cepillo
- [ ] Malla sombra lista antes de marzo
- [ ] Cepa de respaldo viva en interior (`04-medio-y-cultivo-espirulina.md` §7)
