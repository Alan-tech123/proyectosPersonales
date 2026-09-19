# 01 — Diseño Fase 0: reactor de 5 L

El objetivo de esta fase es **uno solo**: mantener espirulina viva y creciendo durante tres semanas
seguidas. Nada de relés, nada de dashboard. Si no ganas estas tres semanas, la electrónica de las
fases siguientes solo instrumenta un fracaso más caro.

---

## 1. Esquema

                          ┌──── tapa holgada (no hermética) ────┐
                          │        salida de gas ──────────┐    │
        ┌─────────────────┴───────────────────────────┐    │    │
        │  ░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░  │    │    │
        │  ░░░  VITROLERO DE VIDRIO, 6 L          ░░  │    ▼    │
    ▓▓  │  ░░░  volumen de trabajo: 4.5 L         ░░  │  ┌──────────┐
    ▓▓  │  ░░░                                    ░░  │  │ trampa   │   a sensor
    ▓▓  │  ░░░   ○ ○ ○  burbujas    ○ ○ ○         ░░  │  │ de agua  │──► de CO₂
    ▓▓  │  ░░░  ○ ○ ○ ○           ○ ○ ○ ○         ░░  │  └──────────┘   (Fase 1)
    ▓▓  │  ░░░ ○ ○ ○ ○ ○         ○ ○ ○ ○ ○        ░░  │
    ▓▓  │  ░░[calentador]░░░░░░░░░░░░░░░░░░░░░░░░░░░  │
    ▓▓  │  ░░▄▄▄▄▄▄▄▄▄░░░░░░░░░░░░▄▄▄▄▄▄▄▄▄░░░░░░░░░  │
    ▲   └───┬─────────────────────────┬───────────────┘
    │       │ difusor                 │ difusor
   tira    ─┴─────────┬───────────────┴─
   LED                │
   5 m          ┌─────┴─────┐
                │ válvulas  │   ← reguladoras de aguja (balancean los 2 difusores)
                │  de aguja │
                └─────┬─────┘
                      │
                ┌─────┴─────┐
                │ANTIRRETORNO│  ← por ENCIMA del nivel del agua, sin excepción
                └─────┬─────┘
                      │
              ┌───────┴────────┐
              │  BOMBA DE AIRE │  ← montada en repisa, arriba del reactor
              │   3–4 L/min    │
              └────────────────┘
                      │
              toma de aire del cuarto

---

## 2. Dimensionamiento

| Parámetro | Valor | Por qué |
|---|---|---|
| Volumen total del recipiente | 6 L | |
| **Volumen de trabajo** | **4.5 L** | Deja cámara de aire: la espuma sube y el burbujeo salpica |
| Área iluminada efectiva | ~0.06 m² | Cilindro de ~18 cm de diámetro; manda el diámetro, no la altura |
| **Caudal de aire** | **2–4 L/min** | 0.5–0.9 VVM (volúmenes de aire por volumen de cultivo por minuto). La práctica estándar en fotobiorreactores es 0.2–1 VVM |
| Producción esperada | 0.5–1.1 g biomasa/día | Ver `00-fisica-y-expectativas.md` §3 |
| CO₂ capturado esperado | **~1–2 g/día** | Y el techo por transferencia a 2 L/min es 3.4 g/día |

**Por qué un frasco ancho y no un tubo alto:** a este volumen manda el área iluminada. Un
vitrolero de 18 cm de diámetro presenta más superficie a la luz que un tubo esbelto del mismo
volumen. La columna alta de la Fase 3 se elige por otras razones (control térmico, tiempo de
contacto del gas), no por rendimiento.

---

## 3. Aireación

La aireación hace **tres** trabajos, no uno: mete CO₂, mantiene las células en suspensión (la
espirulina sedimenta y se autosombrea en horas) y saca el O₂ que se acumula y que a
sobresaturación inhibe la fotosíntesis.

- **Dos difusores** en el fondo, separados, con una válvula de aguja cada uno para balancear el
  flujo. Un solo difusor deja zonas muertas donde el cultivo se asienta.
- **Piedra fina o barra**, nunca la manguera desnuda: la burbuja grande sube rápido, transfiere
  poco CO₂ y agita menos.
- **Continuo, 24 h.** El cultivo no debe quedar sin agitación más de ~2 horas.
- **Válvula antirretorno arriba del nivel del agua.** Si se va la luz, el agua sube por sifón
  hasta la bomba. Ver `07-seguridad.md` §5.
- **Bomba en repisa**, por encima del reactor. Es la segunda defensa contra el mismo sifón.
- **Prefiltro de algodón** en la toma de la bomba: la bomba está jalando aire del cuarto con todo
  y polvo, y ese polvo termina en tu cultivo.

**Espuma.** El medio alcalino con biomasa hace espuma. Un poco es normal. Si desborda, baja el
caudal con las válvulas de aguja y sube la cámara de aire. No uses antiespumantes: son tóxicos
para el cultivo.

---

## 4. Iluminación

La espirulina **satura alrededor de 150–200 µmol/m²/s** de PAR. Por encima de eso no crece más:
se fotoinhibe y se blanquea.

| Meta | Valor | Cómo verificarlo |
|---|---|---|
| PAR en la superficie del vidrio | 150–200 µmol/m²/s | |
| Equivalente en lux con LED blanco 6500 K | **10,000–15,000 lux** | App de luxómetro del celular, o el BH1750 de la Fase 1 |
| Equivalente en lux a pleno sol | ~8,000–11,000 lux | El sol rinde más µmol por lux (~0.0185 contra ~0.014 del LED blanco) |

**Montaje:** tira LED 5050 6500 K enrollada alrededor del frasco, a **3–5 cm** de separación
(un cartón o una lámina de PET como cilindro exterior sostiene la tira). Si la pegas al vidrio,
quemas una franja y dejas el resto oscuro.

**Fotoperiodo:** empieza con **16 h encendido / 8 h apagado** en el temporizador. La espirulina
también crece con luz continua, pero el ciclo oscuro ayuda a que la población se sincronice y
gasta un tercio menos de luz. Si el objetivo es maximizar captura, sube a 18–20 h, sabiendo lo que
cuesta (`00-fisica-y-expectativas.md` §5).

### Los dos modos de operación

| | **Modo solar** (operación normal) | **Modo LED** (arranque, invierno, pruebas) |
|---|---|---|
| Ubicación | Ventana más soleada o patio | Mesa de trabajo, interior |
| Luz | Sol directo filtrado, 4–6 h | Tira LED, 16 h |
| Balance de CO₂ | **Negativo: captura neta** | Emisor neto (~120:1 en contra) |
| Riesgo | Sobrecalentamiento en abril–mayo | Ninguno |
| Cuándo | Siempre que se pueda | Primeras 2 semanas, diciembre–enero, y durante las pruebas controladas de medición |

**Al sol, no lo pongas a sol directo pleno de golpe.** Un cultivo aclimatado a LED se blanquea en
una tarde. Aclimata en una semana: sombra parcial, luego media mañana, luego más. En abril y mayo
usa malla sombra al 30 % o el frasco se te va arriba de 38 °C.

---

## 5. Control térmico

| Temperatura | Qué pasa |
|---|---|
| < 18 °C | Prácticamente no crece |
| 22–28 °C | Crece lento pero seguro |
| **32–35 °C** | **Óptimo** |
| > 38 °C | Daño |
| > 40 °C | Muere |

En Guadalajara, un interior típico anda entre 18 y 26 °C, y en las noches de diciembre y enero
baja a 12–15 °C. Sin calentador el cultivo sobrevive pero crece a la mitad o menos.

**Configuración de las tres protecciones:**

1. Termostato mecánico del propio calentador: **34 °C**.
2. Consigna del firmware (Fase 2): **32 °C con histéresis de ±1 °C**.
3. Corte duro por software: **38 °C**, y el calentador solo enciende si la bomba corre.

En verano el problema es el contrario. Si el frasco pasa de 36 °C: malla sombra, moverlo a sombra
parcial en las horas pico, o poner una botella de agua congelada al lado (nunca hielo dentro).

---

## 6. Tapa, gas de salida y trampa de agua

La tapa va **holgada, no hermética**: el aire que mete la bomba tiene que salir. Una tapa apretada
convierte el frasco en un recipiente a presión.

Para la Fase 1, el gas de salida se conduce a la **trampa de agua** antes del sensor de CO₂:

    frasco ──► manguera ──► frasco chico (trampa) ──► sensor de CO₂
                              ↑
                    condensa el vapor y retiene el aerosol

**Sin trampa, el sensor se arruina.** El gas de salida va saturado de humedad y arrastra gotas de
medio alcalino. La trampa se vacía cada semana (y va tapada: agua parada, ver `07-seguridad.md`).

---

## 7. Orden de armado

1. **Lee `07-seguridad.md` completo.** Instala el contacto GFCI antes que nada.
2. Lava el vitrolero con agua y jabón, enjuaga muy bien, desinfecta con cloro al 1 % durante
   30 minutos y **enjuaga hasta que no huela a cloro**. El cloro residual mata el inóculo.
3. Monta la repisa de la bomba por encima del nivel del reactor.
4. Arma la línea de aire en este orden, de la bomba al frasco:
   `bomba → antirretorno → T → 2 válvulas de aguja → 2 difusores`.
   La antirretorno mira en la dirección correcta (la flecha apunta al reactor).
5. Coloca los difusores en el fondo, separados, y sujétalos: flotan.
6. Monta el cilindro exterior de cartón o PET y enrolla la tira LED a 3–5 cm del vidrio.
7. Instala el calentador **completamente sumergido**, lejos del vidrio, y el termómetro en el
   lado opuesto.
8. Lazos de goteo en todos los cables. Temporizador solo para la luz (bomba y calentador van
   directo al GFCI, sin temporizador).
9. Prueba en seco **con agua purificada sola, 24 h**: verifica que no haya fugas, que las burbujas
   se distribuyan parejo, que el calentador estabilice la temperatura y que no salpique.
10. Recién entonces prepara el medio: [`04-medio-y-cultivo-espirulina.md`](04-medio-y-cultivo-espirulina.md).

> La prueba en seco de 24 h no es opcional. Descubrir una fuga con el medio ya preparado y el
> inóculo dentro cuesta la cepa completa.

---

## 8. Qué esperar

| Semana | Aspecto | Secchi | Notas |
|---|---|---|---|
| 0 | Verde muy pálido, casi transparente | >15 cm | Recién inoculado |
| 1 | Verde claro perceptible | 10–15 cm | Si no cambia nada, revisa temperatura y luz |
| 2 | Verde franco | 5–8 cm | Crecimiento en marcha |
| 3 | Verde intenso | 3–5 cm | **Primera cosecha** |
| 4+ | Se sostiene con cosechas | 3–5 cm | Régimen de operación |

Seguimiento diario y tabla de fallas en
[`05-operacion-mantenimiento.md`](05-operacion-mantenimiento.md).
