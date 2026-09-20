// Pulmón casero de microalgas — firmware principal.
//
// Planificador cooperativo con millis(): nada de delay() en el loop, para que
// el watchdog se alimente y el servidor web responda mientras los sensores
// hacen lo suyo.
//
// Principio de diseño: el control es LOCAL. El WiFi, el servidor y el registro
// son accesorios. Si se cae la red o se va la microSD, el calentador y la
// bomba siguen decidiéndose igual.
//
// Ver docs/01-diseno-f0-5L.md y hardware/conexiones.md.

#include <Arduino.h>
#include <WiFi.h>
#include <esp_task_wdt.h>
#include <time.h>

#include "actuators.h"
#include "config.h"
#include "control.h"
#include "logger.h"
#include "sensors.h"
#include "webserver.h"

using namespace pulmon;

namespace {

constexpr uint32_t kIntervaloControlMs = 1000;
constexpr uint32_t kWatchdogSegundos = 30;

// Tiempos mínimos de conmutación. El calentador es el más lento a propósito:
// ciclarlo rápido acorta su vida y no sirve de nada en 4.5 L de agua.
constexpr uint32_t kReleLuzMinMs = 5000;
constexpr uint32_t kReleBombaMinMs = 5000;
constexpr uint32_t kReleCalentadorMinMs = 30000;

ConfigControl g_cfg;
Rele g_luz, g_bomba, g_calentador;

uint32_t g_ultimo_control_ms = 0;
uint32_t g_ultimo_registro_ms = 0;
bool g_modo_mantenimiento = false;
bool g_hora_valida = false;

// Minuto del día, 0..1439. Solo vale si ya hubo sincronía NTP.
bool minuto_del_dia(uint16_t& minuto) {
  time_t ahora = time(nullptr);
  if (ahora < 1700000000) return false;  // reloj sin sincronizar
  struct tm tm_local;
  localtime_r(&ahora, &tm_local);
  minuto = static_cast<uint16_t>(tm_local.tm_hour * 60 + tm_local.tm_min);
  return true;
}

void ciclo_de_control(uint32_t ahora_ms) {
  const Lecturas& l = sensores_lecturas();

  if (web_mantenimiento_pedido()) {
    g_modo_mantenimiento = !g_modo_mantenimiento;
    web_limpiar_mantenimiento();
    Serial.printf("[control] modo mantenimiento: %s\n",
                  g_modo_mantenimiento ? "ENCENDIDO" : "apagado");
  }

  EstadoEntrada e;
  e.temp_cultivo = l.temp_cultivo;
  e.ph = l.ph;
  e.co2 = l.co2_entrada;
  e.bomba_encendida = g_bomba.encendido();
  e.bomba_parada_ms = g_bomba.encendido() ? 0 : g_bomba.ms_en_estado(ahora_ms);
  e.modo_mantenimiento = g_modo_mantenimiento;
  e.calentador_encendido = g_calentador.encendido();
  e.millis_ahora = ahora_ms;

  uint16_t minuto = 0;
  e.hora_valida = minuto_del_dia(minuto);
  e.minuto_del_dia = minuto;
  g_hora_valida = e.hora_valida;

  // Orden importante: primero la bomba. El calentador depende de que esté
  // corriendo, así que se decide con el estado ya actualizado.
  g_bomba.pedir(decidir_bomba(e, g_cfg), ahora_ms);
  e.bomba_encendida = g_bomba.encendido();

  g_calentador.pedir(decidir_calentador(e, g_cfg), ahora_ms);
  g_luz.pedir(decidir_luz(e, g_cfg), ahora_ms);

  const uint8_t alarmas = evaluar_alarmas(e, g_cfg);

  const EstadoReles reles = {g_luz.encendido(), g_bomba.encendido(),
                             g_calentador.encendido()};
  web_publicar_estado(l, reles, alarmas, g_modo_mantenimiento);

  if (ahora_ms - g_ultimo_registro_ms >= INTERVALO_REGISTRO_MS) {
    g_ultimo_registro_ms = ahora_ms;
    registro_escribir(l, reles, alarmas, g_hora_valida);
  }
}

}  // namespace

void setup() {
  Serial.begin(115200);
  delay(300);
  Serial.println();
  Serial.println("=== Pulmon de microalgas ===");

  g_cfg = config_por_defecto();
#ifdef TEMP_CONSIGNA_C
  g_cfg.temp_consigna_c = TEMP_CONSIGNA_C;
#endif
#ifdef LUZ_ENCIENDE_MIN
  g_cfg.luz_enciende_min = LUZ_ENCIENDE_MIN;
#endif
#ifdef LUZ_APAGA_MIN
  g_cfg.luz_apaga_min = LUZ_APAGA_MIN;
#endif

  const uint32_t ahora = millis();

  // Los relés primero que nada: así quedan en apagado antes de que cualquier
  // otra cosa pueda fallar y dejarlos en un estado indefinido.
  g_luz.iniciar(PIN_RELE_LUZ, RELES_ACTIVO_BAJO, kReleLuzMinMs, kReleLuzMinMs, ahora);
  g_bomba.iniciar(PIN_RELE_BOMBA, RELES_ACTIVO_BAJO, kReleBombaMinMs,
                  kReleBombaMinMs, ahora);
  g_calentador.iniciar(PIN_RELE_CALENTADOR, RELES_ACTIVO_BAJO,
                       kReleCalentadorMinMs, kReleCalentadorMinMs, ahora);
  Serial.println("[setup] reles inicializados en APAGADO");

  if (!sensores_iniciar()) {
    Serial.println("[setup] algun sensor no respondio; se sigue en modo degradado");
  }

  registro_iniciar();

  if (web_iniciar()) {
    configTzTime(ZONA_HORARIA, SERVIDOR_NTP);
  }

  // Watchdog. La firma de un argumento corresponde al core 2.x de Arduino-ESP32
  // (platform espressif32 6.x, que es el que fija platformio.ini).
  esp_task_wdt_init(kWatchdogSegundos, true);
  esp_task_wdt_add(nullptr);

  Serial.println("[setup] listo");
}

void loop() {
  esp_task_wdt_reset();

  const uint32_t ahora = millis();

  sensores_actualizar(ahora);
  web_atender();

  if (ahora - g_ultimo_control_ms >= kIntervaloControlMs) {
    g_ultimo_control_ms = ahora;
    ciclo_de_control(ahora);
  }

  // Cede tiempo a las tareas de WiFi del core sin bloquear el planificador.
  delay(5);
}
