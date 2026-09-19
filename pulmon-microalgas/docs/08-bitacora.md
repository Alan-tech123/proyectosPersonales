# 08 — Bitácora

La bitácora es lo que convierte esto en un experimento en vez de una pecera. Sin fechas y números,
en tres meses no vas a poder explicar por qué un cultivo funcionó y otro no.

---

## Registro diario

Copia esta tabla a una hoja de cálculo o imprímela.

| Fecha | Hora | T (°C) | pH (tira) | Secchi (cm) | Color | Olor | Nivel | Notas |
|---|---|---|---|---|---|---|---|---|
| | | | | | | | | |

**Código de color:** `1` pálido · `2` verde claro · `3` verde franco · `4` verde intenso ·
`5` oliva/café (alarma)
**Código de olor:** `OK` a alga/mar · `?` raro · `X` pútrido o amoniaco (alarma)

---

## Registro semanal

| Fecha | pH (medidor) | EC (mS/cm) | Secchi | Cosecha húmeda (g) | Biomasa seca (g) | CO₂ fijado (g) = seca × 1.8 | Mantenimiento | Notas |
|---|---|---|---|---|---|---|---|---|
| | | | | | | | | |

---

## Registro de eventos

Todo lo que cambies o que pase fuera de lo normal. Es el registro que más vale cuando algo falla.

| Fecha | Evento | Detalle |
|---|---|---|
| | Inoculación | Paso, volumen, origen de la cepa |
| | Ajuste de pH | Cuánto carbonato, pH antes y después |
| | Cambio de fotoperiodo | De X h a Y h, motivo |
| | Reposición | Agua o medio, cuántos litros |
| | Falla | Qué pasó, qué hiciste |
| | Prueba de medición | Número de corrida, resultado |

---

## Registro de pruebas de CO₂

Una fila por corrida del protocolo de `06-protocolo-medicion-co2.md`.

| # | Fecha | Tipo (fuga / oscuro / luz) | V cámara (L) | ppm inicial | ppm final | Duración (h) | Pendiente (ppm/h) | g CO₂/día | Notas |
|---|---|---|---|---|---|---|---|---|---|
| | | | | | | | | | |

---

## Plantilla CSV

Si prefieres capturar en hoja de cálculo, estos son los encabezados que
`analisis/analizar_log.py` entiende para el registro manual:

    fecha,hora,temp_c,ph,secchi_cm,color,olor,nivel_ml,cosecha_humeda_g,biomasa_seca_g,notas

El firmware de la Fase 1 genera su propio CSV automático con este otro formato:

    timestamp,co2_ppm,temp_c,rh_pct,temp_cultivo_c,lux,ph,rele_luz,rele_bomba,rele_calentador,flags

---

## Qué revisar al cabo de un mes

1. ¿La biomasa seca acumulada × 1.8 se parece a lo que dio el método de cámara?
   **Si difieren más del 25 %, uno de los dos métodos está mal.** Ver
   `06-protocolo-medicion-co2.md` §7.
2. ¿El pH subió de forma sostenida? Es señal de consumo de carbono, o sea, de captura.
3. ¿Cuántos días estuvo fuera del rango 28–36 °C? Es el predictor más fuerte de baja productividad.
4. ¿Cuánto llevas gastado en luz? `kWh × 0.44 = kg CO₂ emitidos`. Compáralo, sin hacer trampa,
   contra los gramos capturados.
