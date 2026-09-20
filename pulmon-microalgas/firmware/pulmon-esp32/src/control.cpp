#include "control.h"

namespace pulmon {

namespace {
constexpr uint16_t kMinutosPorDia = 1440;
}

ConfigControl config_por_defecto() {
  ConfigControl c;
  c.temp_consigna_c = 32.0f;
  c.temp_histeresis_c = 1.0f;
  c.temp_corte_duro_c = 38.0f;   // la espirulina muere arriba de 40 °C
  c.lectura_max_edad_ms = 120000;  // 2 min
  c.luz_enciende_min = 6 * 60;   // 06:00
  c.luz_apaga_min = 22 * 60;     // 22:00 -> fotoperiodo 16/8
  c.bomba_paro_max_ms = 2UL * 60UL * 60UL * 1000UL;  // 2 h
  c.ph_alarma_bajo = 8.5f;
  c.temp_alarma_baja_c = 28.0f;
  c.temp_alarma_alta_c = 36.0f;
  return c;
}

bool lectura_utilizable(const Lectura& l, const ConfigControl& cfg) {
  return l.valida && l.edad_ms <= cfg.lectura_max_edad_ms;
}

bool decidir_calentador(const EstadoEntrada& e, const ConfigControl& cfg) {
  // 1. Sin temperatura confiable no se calienta. Fallar hacia apagado.
  if (!lectura_utilizable(e.temp_cultivo, cfg)) return false;

  // 2. Sin circulación no se calienta, aunque la temperatura sea baja.
  if (!e.bomba_encendida) return false;

  const float t = e.temp_cultivo.valor;

  // 3. Corte duro, por encima de cualquier otra consideración.
  if (t >= cfg.temp_corte_duro_c) return false;

  // 4. Histéresis: la banda evita que el relé oscile en la consigna.
  if (e.calentador_encendido) {
    return t < cfg.temp_consigna_c;
  }
  return t < (cfg.temp_consigna_c - cfg.temp_histeresis_c);
}

bool decidir_luz_respaldo(uint32_t millis_ahora, const ConfigControl& cfg) {
  // Duración del encendido, en minutos, respetando el cruce de medianoche.
  uint16_t encendido_min =
      (cfg.luz_apaga_min + kMinutosPorDia - cfg.luz_enciende_min) % kMinutosPorDia;
  if (encendido_min == 0) return false;

  uint32_t minuto_del_ciclo = (millis_ahora / 60000UL) % kMinutosPorDia;
  return minuto_del_ciclo < encendido_min;
}

bool decidir_luz(const EstadoEntrada& e, const ConfigControl& cfg) {
  if (!e.hora_valida) return decidir_luz_respaldo(e.millis_ahora, cfg);

  // enciende == apaga significaría 0 h o 24 h; se toma como apagado.
  if (cfg.luz_enciende_min == cfg.luz_apaga_min) return false;

  const uint16_t m = e.minuto_del_dia % kMinutosPorDia;

  if (cfg.luz_enciende_min < cfg.luz_apaga_min) {
    // Horario normal dentro del mismo día: [enciende, apaga)
    return m >= cfg.luz_enciende_min && m < cfg.luz_apaga_min;
  }
  // Cruza la medianoche: [enciende, 24:00) U [00:00, apaga)
  return m >= cfg.luz_enciende_min || m < cfg.luz_apaga_min;
}

bool decidir_bomba(const EstadoEntrada& e, const ConfigControl& cfg) {
  if (!e.modo_mantenimiento) return true;
  // Aun en mantenimiento, la bomba vuelve sola al llegar al tope: el cultivo
  // sedimenta y se autosombrea si se queda quieto.
  return e.bomba_parada_ms >= cfg.bomba_paro_max_ms;
}

uint8_t evaluar_alarmas(const EstadoEntrada& e, const ConfigControl& cfg) {
  uint8_t a = ALARMA_NINGUNA;

  if (lectura_utilizable(e.temp_cultivo, cfg)) {
    const float t = e.temp_cultivo.valor;
    if (t < cfg.temp_alarma_baja_c || t > cfg.temp_alarma_alta_c) a |= ALARMA_TEMP_FUERA;
    if (t >= cfg.temp_corte_duro_c) a |= ALARMA_SOBRETEMP;
  } else {
    a |= ALARMA_SENSOR_TEMP;
  }

  if (lectura_utilizable(e.ph, cfg) && e.ph.valor < cfg.ph_alarma_bajo) {
    a |= ALARMA_PH_BAJO;
  }

  if (!e.bomba_encendida && e.bomba_parada_ms >= cfg.bomba_paro_max_ms) {
    a |= ALARMA_BOMBA_PARADA;
  }

  if (!e.hora_valida) a |= ALARMA_SIN_HORA;

  return a;
}

void alarmas_a_texto(uint8_t alarmas, char* destino, uint32_t tam) {
  if (destino == nullptr || tam == 0) return;
  destino[0] = '\0';
  if (alarmas == ALARMA_NINGUNA) {
    if (tam >= 3) {
      destino[0] = 'O';
      destino[1] = 'K';
      destino[2] = '\0';
    }
    return;
  }

  struct Par { uint8_t bandera; const char* nombre; };
  static const Par kPares[] = {
      {ALARMA_PH_BAJO, "PH"},        {ALARMA_TEMP_FUERA, "TEMP"},
      {ALARMA_SENSOR_TEMP, "SENSOR"},{ALARMA_SOBRETEMP, "SOBRETEMP"},
      {ALARMA_BOMBA_PARADA, "BOMBA"},{ALARMA_SIN_HORA, "SINHORA"},
  };

  uint32_t pos = 0;
  for (const Par& p : kPares) {
    if ((alarmas & p.bandera) == 0) continue;
    if (pos > 0 && pos + 1 < tam) destino[pos++] = '|';
    for (const char* c = p.nombre; *c != '\0' && pos + 1 < tam; ++c) {
      destino[pos++] = *c;
    }
  }
  destino[pos < tam ? pos : tam - 1] = '\0';
}

}  // namespace pulmon
