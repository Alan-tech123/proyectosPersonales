# Pulmón casero de microalgas — Espirulina, Guadalajara

Fotobiorreactor doméstico de *Arthrospira* (espirulina) que captura CO₂ del aire de la casa,
instrumentado con ESP32, construido **íntegramente con materiales conseguibles en Guadalajara,
Jalisco**.

---

## Lee esto antes de comprar nada

Este aparato **fija CO₂ y libera O₂**. No filtra partículas, no destruye compuestos orgánicos
volátiles, no quita moho ni olores. Para eso sirve ventilar y un filtro HEPA, y cuesta menos.

Y la escala es la que es:

| Configuración | Área iluminada | CO₂ capturado/día | % de lo que exhala 1 persona |
|---|---|---|---|
| Frasco de 5 L (Fase 0) | 0.06 m² | **1.6 g** | 0.16 % |
| Columna de 20 L (Fase 3) | 0.15 m² | **4 g** | 0.4 % |
| Panel de patio | 3.7 m² | **100 g** | 10 % |
| **Azotea completa** | **37 m²** | **1,000 g** | **100 %** |

Compensar la respiración de **una** persona pide ~37 m² de algas a pleno sol, cosechadas todos los
días. Ese número no aparece en los videos de "pulmón casero" y es la razón por la que aquí el
objetivo es **medir la captura de verdad**, no prometer aire limpio.

Dos consecuencias más, que el diseño asume desde el principio:

- **Con LED de la red, el sistema emite ~120 veces más CO₂ del que captura** (0.63 kWh/día ×
  440 g CO₂/kWh contra 2.3 g fijados). Solo con **luz solar** el balance se vuelve negativo.
  Guadalajara tiene 5.5–6.5 kWh/m²/día: el reactor va en la ventana más soleada o en el patio.
- **De noche, a oscuras, el cultivo respira y produce CO₂.** Poco, pero medible.

Los cálculos completos, con supuestos explícitos y corregidos por la altitud de Guadalajara
(1,566 m → el CO₂ pesa 1.49 g/L, no 1.80), están en
[`docs/00-fisica-y-expectativas.md`](docs/00-fisica-y-expectativas.md).

### Entonces, ¿para qué sirve?

1. Es un sistema vivo de captura de CO₂ que puedes **medir con instrumentos propios** y defender
   con datos.
2. Produce biomasa real de espirulina.
3. La instrumentación —ESP32, sensores de CO₂, control con enclavamientos de seguridad, registro y
   dashboard— es un proyecto de ingeniería completo por sí solo.

**Objetivo verificable del proyecto:** demostrar, con dos métodos independientes que concuerden
dentro del 25 %, una tasa de fijación de CO₂ medida, y sostenerla 4 semanas seguidas.

---

## Fases

El proyecto es acumulativo. Cada fase deja algo funcionando y cada una se puede abandonar sin
desperdiciar la anterior.

| Fase | Qué es | Costo estimado (MXN) | Estado |
|---|---|---|---|
| **F0-A** | 5 L de cultivo vivo, operación manual, sin código | $1,150–1,550 (austera ~$950) | Documentada |
| **F0-B** | Calentador, medidor de pH y báscula: lo que la hace medible | +$800–1,500 | Documentada |
| **F1** | ESP32 + CO₂ + temperatura + luz, registro a microSD y dashboard | +$1,500–2,800 | Firmware escrito |
| **F2** | Relés de luz, bomba y calentador con enclavamientos | +$1,100–2,250 | Firmware escrito, lógica probada |
| **F3** | Columna de 20–40 L al sol | +$2,000–4,250 | Documentada |

Proyecto completo: **$6,500–12,350 MXN**. El desglose pieza por pieza está en
[`docs/03-materiales-guadalajara.md`](docs/03-materiales-guadalajara.md).

**F0 es el filtro real del proyecto.** Mantener espirulina viva tres semanas seguidas es lo que
hace fracasar la mayoría de los intentos caseros. No instrumentes un cultivo que se va a morir:
gana primero las tres semanas.

---

## Por dónde empezar

1. [`docs/00-fisica-y-expectativas.md`](docs/00-fisica-y-expectativas.md) — los números. Si no te
   convencen, mejor saberlo hoy.
2. [`docs/07-seguridad.md`](docs/07-seguridad.md) — eléctrica, química y biológica. **Antes** de
   comprar, no después.
3. [`docs/03-materiales-guadalajara.md`](docs/03-materiales-guadalajara.md) — la lista de compras
   con proveedores y direcciones reales en GDL.
4. [`docs/01-diseno-f0-5L.md`](docs/01-diseno-f0-5L.md) — cómo se arma.
5. [`docs/04-medio-y-cultivo-espirulina.md`](docs/04-medio-y-cultivo-espirulina.md) — el medio y el
   arranque del cultivo.
6. [`docs/05-operacion-mantenimiento.md`](docs/05-operacion-mantenimiento.md) — el día a día y la
   tabla de fallas.
7. [`docs/06-protocolo-medicion-co2.md`](docs/06-protocolo-medicion-co2.md) — cómo medir sin
   engañarte.
8. [`firmware/pulmon-esp32/README.md`](firmware/pulmon-esp32/README.md) y
   [`hardware/conexiones.md`](hardware/conexiones.md) — la electrónica, cuando el cultivo ya lleve
   tres semanas vivo.
9. [`docs/02-diseno-f3-columna-20L.md`](docs/02-diseno-f3-columna-20L.md) — la columna al sol, que
   es donde el aparato por fin captura más de lo que gasta.

---

## Contenido del repositorio

    docs/         Diseño, materiales, cultivo, operación, medición y seguridad
    firmware/     Firmware ESP32 (PlatformIO): sensores, control, registro, dashboard web
    analisis/     Script de Python que convierte los CSV en g CO₂/día y gráficas
    hardware/     Pinout, diagrama de conexiones y cableado de 127 V

## Qué está verificado y qué no

| Qué | Estado |
|---|---|
| Lógica de control del firmware | **49 pruebas pasan** (`make -C firmware/pulmon-esp32/test/test_control`) |
| Script de análisis | **Verificado**: recupera 1.61 g CO₂/día contra 1.60 real en datos sintéticos (0.6 % de error) |
| Dashboard | **Renderizado y revisado** en tema claro y oscuro, paleta validada |
| Compilación del firmware para ESP32 | **Sin verificar**: requiere PlatformIO y el toolchain Xtensa |
| Todo lo físico | **Sin verificar**: son números calculados, no medidos. Medirlos es el punto del proyecto |

---

## Advertencia sanitaria

**No consumas la biomasa** sin estar seguro de la identidad de la cepa y del estado del cultivo.
Un cultivo casero puede contaminarse con cianobacterias productoras de microcistinas, que son
hepatotóxicas y **no se destruyen al secar ni al hervir**. Los criterios de alarma y de desecho
están en [`docs/07-seguridad.md`](docs/07-seguridad.md). El medio a pH 10 irrita piel y ojos, y no
debe tirarse al drenaje ni a las macetas sin neutralizar.
