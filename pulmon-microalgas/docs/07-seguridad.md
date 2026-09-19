# 07 — Seguridad

Léelo antes de comprar, no después. Hay tres familias de riesgo y las tres son reales.

---

## 1. Riesgo eléctrico — 127 V a centímetros de 5 litros de agua salina

El medio Zarrouk es **agua con ~20 g/L de sales disueltas**: conduce mucho mejor que el agua de
la llave. Una fuga a tierra aquí no es teórica.

### Obligatorio

- **Contacto GFCI** (interruptor de falla a tierra, el de los botones *TEST* / *RESET*, en Home
  Depot como "contacto GFCI 15 A"). Todo el sistema —bomba, calentador, luz, ESP32— se alimenta de
  ahí. Es el único componente de esta lista que puede salvarte la vida. Pruébalo con el botón
  *TEST* una vez al mes.
- **Lazo de goteo** (*drip loop*) en cada cable: antes de llegar al contacto, el cable baja
  formando una U por debajo del nivel del enchufe, para que el agua que escurra gotee al piso y no
  entre al contacto.
- **Todas las conexiones de 127 V dentro de una caja cerrada**, montada en la pared y **por encima**
  del nivel del agua, nunca en el piso junto al reactor.
- **Fusible** de 2 A en la alimentación de la caja de control (Fase 2).

### El calentador es la pieza peligrosa

- **Nunca lo conectes fuera del agua.** El vidrio se agrieta por choque térmico en segundos y el
  resistivo queda expuesto.
- **Antes de cualquier cambio de agua o cosecha: desconéctalo y espera 15 minutos** a que se
  enfríe. Si lo sacas caliente y lo tocas o lo mojas, truena.
- En el firmware, el calentador **solo enciende si la bomba está corriendo** y la temperatura es
  válida. Sin circulación, el agua junto al resistivo hierve localmente aunque el termostato lea
  28 °C. Ver `firmware/.../control.cpp`.
- Corte duro por software a **38 °C** y termostato mecánico propio del calentador puesto a 34 °C:
  dos protecciones independientes.

### Relés (Fase 2)

- Módulo de relés **con optoacoplador**, alimentado por una fuente separada de la del ESP32.
- **Todos los relés arrancan en OFF** y vuelven a OFF tras un reinicio o un disparo del watchdog.
- No uses los relés para conmutar 127 V con cable calibre 22 de protoboard. Cable calibre 16 o 14,
  terminales atornilladas, y la parte de 127 V físicamente separada de la de 5 V dentro de la caja.

---

## 2. Riesgo químico — el medio es alcalino, los nutrientes son oxidantes

### El medio (pH 9.5–10.5)

Es una solución de carbonato y bicarbonato de sodio. **Irrita piel y ojos.** No es ácido de
batería, pero una salpicadura al ojo sí es una urgencia.

- **Guantes de nitrilo y lentes de seguridad** al preparar el medio, al ajustar pH y al cosechar.
- Salpicadura en el ojo: **enjuagar 15 minutos con agua corriente** y acudir al médico. No frotar.
- Salpicadura en piel: enjuagar con agua abundante. La sensación jabonosa es normal en álcali.
- Prepara el medio con la ventana abierta y **agrega las sales al agua**, nunca al revés.

### Los nutrientes secos

- **Los nitratos (NaNO₃, KNO₃) son oxidantes.** Guárdalos en recipiente cerrado y etiquetado,
  lejos de ácidos, de solventes, de aceites, de azúcar y de cualquier fuente de calor.
- **Nunca mezcles nitratos con ácidos**: liberan óxidos de nitrógeno, que son gases tóxicos.
- El EDTA y los sulfatos son de bajo riesgo, pero se etiquetan igual.
- **Todo bajo llave o en alto, fuera del alcance de niños y mascotas.** El nitrato de potasio
  parece sal de mesa.

### Desecho — esto se hace mal muy seguido

- **No tires el medio a las macetas ni al jardín.** Tiene 10–20 g/L de sodio: destruye la
  estructura del suelo y mata la planta.
- **Antes de tirarlo al drenaje, neutralízalo** a pH 7–8 con vinagre blanco o ácido cítrico,
  despacio y removiendo (burbujea CO₂). Un frasco de 5 L pide del orden de 200–400 mL de vinagre;
  ve midiendo con las tiras.
- Si tu casa tiene **fosa séptica**, no descargues ahí volúmenes grandes de agua salina: mata la
  flora de la fosa. Neutraliza y diluye mucho, o desecha por partes.

---

## 3. Riesgo biológico — el que importa si piensas comerte la biomasa

### No consumas la biomasa de este reactor

La espirulina es un alimento seguro cuando se produce con control. Un cultivo casero no lo tiene.
El riesgo concreto es la contaminación con otras cianobacterias —*Microcystis*, *Anabaena*,
*Planktothrix*— que producen **microcistinas**, toxinas hepáticas que:

- **no se destruyen al secar,**
- **no se destruyen al hervir,**
- no se ven, no se huelen y no se distinguen a simple vista del cultivo sano,
- no se pueden descartar en casa sin una prueba ELISA de laboratorio.

Ha habido casos documentados de suplementos comerciales de espirulina contaminados con
microcistinas. Un frasco en tu cocina no está en mejor posición.

**Postura de este proyecto:** la biomasa se cosecha, se pesa y se seca **para gravimetría**
(método de verificación de la captura de CO₂), y después se desecha. Si aun así decides
consumirla, es tu decisión informada, y el mínimo razonable es: cepa de proveedor identificado,
pH documentado por encima de 9.5 **sin interrupción** desde el inóculo, y análisis de laboratorio.

Además, la espirulina está **contraindicada** en fenilcetonuria (PKU) y hay que tener cuidado en
enfermedades autoinmunes; y el cultivo acumula metales pesados que vengan del agua o de los
fertilizantes agrícolas de grado no alimentario.

### Aerosoles

Un cultivo burbujeando **aerosoliza**. Las gotas finas llevan células y medio alcalino.

- Mantén el recipiente **tapado de forma holgada** (que salga el aire, que no salpique).
- No lo pongas en la recámara si alguien en casa tiene asma o alergias respiratorias.
- El gas de salida hacia el sensor pasa por una **trampa de agua**; esa trampa también retiene
  buena parte del aerosol.

### Mosquitos — atención especial en Guadalajara

Agua estancada en una ciudad con temporada de dengue y *Aedes aegypti* es un problema de salud
pública, no una molestia. El medio a pH 10 y en movimiento es hostil a las larvas, **pero los
recipientes auxiliares no lo son**: la trampa de agua, la charola de goteo, la cubeta de cosecha,
el garrafón de reserva.

- Todo recipiente auxiliar: tapado o vaciado. Revisión semanal, sin excepción.
- El reactor siempre tapado y siempre burbujeando.

### Si el cultivo se contamina

Señales de alarma (detalle y diagnóstico en `05-operacion-mantenimiento.md`):

- olor pútrido, a drenaje o a amoniaco fuerte;
- **pH que cae por debajo de 8.5** — es la señal más temprana y confiable;
- natas superficiales verde azulado oscuro o espuma persistente que no se rompe;
- color que vira a verde oliva, amarillo o café;
- agua turbia con las algas sedimentadas al fondo.

**Qué hacer:** desecharlo. No intentes rescatarlo pasando el inóculo a medio nuevo: te llevas la
contaminación. Neutraliza (sección 2), desecha, lava el recipiente con agua y jabón, desinfecta con
cloro al 1 % durante 30 minutos, **enjuaga muy bien** (el cloro residual mata el siguiente inóculo)
y vuelve a empezar desde una cepa nueva.

---

## 4. Lista de verificación antes de energizar

- [ ] Contacto GFCI instalado y probado con el botón TEST
- [ ] Lazo de goteo en todos los cables
- [ ] Todas las conexiones de 127 V en caja cerrada, sobre el nivel del agua
- [ ] Calentador completamente sumergido y con su termostato en 34 °C
- [ ] Válvulas antirretorno instaladas en las mangueras de aire, **arriba** del nivel del agua
- [ ] Guantes y lentes en el mismo lugar donde trabajas
- [ ] Nutrientes secos etiquetados, cerrados y fuera del alcance de niños
- [ ] Recipiente tapado; ningún recipiente auxiliar destapado con agua parada
- [ ] Vinagre o ácido cítrico a la mano para neutralizar

## 5. Por qué las válvulas antirretorno no son opcionales

Cuando la bomba de aire se apaga (o se va la luz), el agua del reactor **sube por la manguera por
sifón** hasta la bomba, la inunda, y de ahí sigue al contacto. Es la falla más común y más tonta de
estos sistemas. Dos defensas, y se ponen las dos:

1. Válvula antirretorno en cada línea de aire.
2. La bomba montada **por encima del nivel del agua**, no en el piso junto al reactor.
