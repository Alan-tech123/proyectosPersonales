// Lógica de control del pulmón de microalgas.
//
// Este módulo es C++ puro a propósito: no incluye Arduino.h ni toca hardware.
// Así se compila y se prueba en la computadora ("pio test -e native", o el
// Makefile de test/test_control) sin necesidad de tener el ESP32 conectado.
//
// Regla de diseño: todas las decisiones son funciones puras. Reciben el estado,
// devuelven qué debe estar encendido. No leen sensores ni mueven relés, para
// que cada caso peligroso se pueda provocar en una prueba.

#ifndef PULMON_CONTROL_H
#define PULMON_CONTROL_H

#include <stdint.h>

namespace pulmon {

// Una medición que puede no ser confiable.
//
// Un sensor desconectado NO devuelve cero: devuelve valida=false. La diferencia
// importa porque un cero se parece mucho a "hace mucho frío" y encendería el
// calentador para siempre.
struct Lectura {
  float valor = 0.0f;
  bool valida = false;
  uint32_t edad_ms = 0;  // tiempo desde la última lectura buena
};

struct ConfigControl {
  // Térmico
  float temp_consigna_c;      // apaga el calentador al llegar aquí
  float temp_histeresis_c;    // enciende en (consigna - histéresis)
  float temp_corte_duro_c;    // por encima de esto, calentador off pase lo que pase

  // Validez de las lecturas
  uint32_t lectura_max_edad_ms;

  // Fotoperiodo, en minutos desde la medianoche
  uint16_t luz_enciende_min;
  uint16_t luz_apaga_min;

  // Bomba
  uint32_t bomba_paro_max_ms;  // nunca parada más que esto

  // Umbrales de alarma
  float ph_alarma_bajo;
  float temp_alarma_baja_c;
  float temp_alarma_alta_c;
};

// Valores del diseño de la Fase 0 (ver docs/01-diseno-f0-5L.md §5).
ConfigControl config_por_defecto();

struct EstadoEntrada {
  Lectura temp_cultivo;
  Lectura ph;
  Lectura co2;

  bool bomba_encendida = false;
  uint32_t bomba_parada_ms = 0;      // cuánto lleva parada; 0 si está corriendo
  bool modo_mantenimiento = false;   // permite parar la bomba a propósito

  bool calentador_encendido = false; // estado actual: lo necesita la histéresis

  bool hora_valida = false;          // ¿hay sincronía NTP?
  uint16_t minuto_del_dia = 0;       // 0..1439
  uint32_t millis_ahora = 0;         // respaldo cuando no hay hora
};

enum Alarma : uint8_t {
  ALARMA_NINGUNA      = 0,
  ALARMA_PH_BAJO      = 1 << 0,  // contaminación: la señal más temprana
  ALARMA_TEMP_FUERA   = 1 << 1,  // fuera de 28-36 °C
  ALARMA_SENSOR_TEMP  = 1 << 2,  // sin lectura válida de temperatura
  ALARMA_SOBRETEMP    = 1 << 3,  // por encima del corte duro
  ALARMA_BOMBA_PARADA = 1 << 4,  // parada más de lo permitido
  ALARMA_SIN_HORA     = 1 << 5,  // sin NTP: el fotoperiodo va por respaldo
};

// ¿Se puede usar esta lectura para decidir? Válida y no rancia.
bool lectura_utilizable(const Lectura& l, const ConfigControl& cfg);

// Calentador. Enclavamientos, en orden de prioridad:
//   1. sin lectura de temperatura utilizable -> OFF
//   2. bomba parada -> OFF (sin circulación el agua hierve junto al resistivo
//      aunque el termostato lea 28 °C)
//   3. temperatura >= corte duro -> OFF
//   4. histéresis: enciende bajo (consigna - histéresis), apaga en consigna
bool decidir_calentador(const EstadoEntrada& e, const ConfigControl& cfg);

// Luz por fotoperiodo. Maneja el cruce de medianoche (enciende 22:00, apaga
// 06:00) y cae al respaldo por millis() si no hay hora sincronizada.
bool decidir_luz(const EstadoEntrada& e, const ConfigControl& cfg);

// Respaldo sin NTP: ciclo de 24 h contado desde el arranque.
bool decidir_luz_respaldo(uint32_t millis_ahora, const ConfigControl& cfg);

// Bomba: continua, salvo en mantenimiento, y aun así con tope de tiempo.
bool decidir_bomba(const EstadoEntrada& e, const ConfigControl& cfg);

// Banderas de alarma combinadas con OR.
uint8_t evaluar_alarmas(const EstadoEntrada& e, const ConfigControl& cfg);

// Texto corto para la columna "flags" del CSV, p.ej. "PH|TEMP" u "OK".
// Escribe en destino como máximo (tam-1) caracteres más el terminador.
void alarmas_a_texto(uint8_t alarmas, char* destino, uint32_t tam);

}  // namespace pulmon

#endif  // PULMON_CONTROL_H
