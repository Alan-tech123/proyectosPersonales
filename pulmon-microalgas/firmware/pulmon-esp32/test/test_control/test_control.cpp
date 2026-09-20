// Pruebas de la lógica de control.
//
// Se corren de dos formas:
//   pio test -e native              (PlatformIO, test_framework = custom)
//   make -C test/test_control       (g++ directo, sin instalar PlatformIO)
//
// El binario devuelve 0 si todo pasa y 1 si algo falla, que es lo que ambos
// entornos usan para decidir.

#include <cstdio>
#include <cstring>

#include "../../src/control.h"

using namespace pulmon;

static int fallas = 0;
static int corridas = 0;

#define VERIFICAR(cond, descripcion)                                        \
  do {                                                                      \
    ++corridas;                                                             \
    if (cond) {                                                             \
      std::printf("  ok    %s\n", descripcion);                             \
    } else {                                                                \
      std::printf("  FALLA %s\n        (%s:%d)\n", descripcion,             \
                  __FILE__, __LINE__);                                      \
      ++fallas;                                                             \
    }                                                                       \
  } while (0)

// Estado sano de referencia: cultivo frío, bomba corriendo, todo válido.
// Cada prueba parte de aquí y rompe una sola cosa.
static EstadoEntrada estado_base() {
  EstadoEntrada e;
  e.temp_cultivo = {25.0f, true, 0};
  e.ph = {10.1f, true, 0};
  e.co2 = {520.0f, true, 0};
  e.bomba_encendida = true;
  e.bomba_parada_ms = 0;
  e.modo_mantenimiento = false;
  e.calentador_encendido = false;
  e.hora_valida = true;
  e.minuto_del_dia = 12 * 60;
  e.millis_ahora = 0;
  return e;
}

static void prueba_calentador_enclavamientos() {
  std::printf("\nCalentador: enclavamientos de seguridad\n");
  const ConfigControl cfg = config_por_defecto();

  EstadoEntrada e = estado_base();
  VERIFICAR(decidir_calentador(e, cfg),
            "enciende con cultivo frio, bomba corriendo y sensor valido");

  // 1. Sensor inválido: el caso que un "return 0.0" convertiría en desastre.
  e = estado_base();
  e.temp_cultivo.valida = false;
  VERIFICAR(!decidir_calentador(e, cfg),
            "NO enciende con lectura de temperatura invalida");

  // 2. Lectura rancia: el sensor responde pero dejó de actualizarse.
  e = estado_base();
  e.temp_cultivo.edad_ms = cfg.lectura_max_edad_ms + 1;
  VERIFICAR(!decidir_calentador(e, cfg),
            "NO enciende con lectura mas vieja que el limite");

  e = estado_base();
  e.temp_cultivo.edad_ms = cfg.lectura_max_edad_ms;
  VERIFICAR(decidir_calentador(e, cfg),
            "si enciende con lectura justo en el limite de edad");

  // 3. Bomba parada: sin circulación el agua hierve junto al resistivo.
  e = estado_base();
  e.bomba_encendida = false;
  VERIFICAR(!decidir_calentador(e, cfg),
            "NO enciende con la bomba apagada");

  // 4. Corte duro.
  e = estado_base();
  e.temp_cultivo.valor = 38.0f;
  e.calentador_encendido = true;
  VERIFICAR(!decidir_calentador(e, cfg),
            "corta exactamente en 38.0 C");

  e.temp_cultivo.valor = 42.0f;
  VERIFICAR(!decidir_calentador(e, cfg),
            "sigue cortado muy por encima del limite");

  // El corte duro gana aunque todo lo demás pida calor.
  e = estado_base();
  e.temp_cultivo.valor = 39.0f;
  e.calentador_encendido = true;
  e.bomba_encendida = true;
  VERIFICAR(!decidir_calentador(e, cfg),
            "el corte duro gana sobre la histeresis");
}

static void prueba_calentador_histeresis() {
  std::printf("\nCalentador: histeresis sin oscilacion\n");
  const ConfigControl cfg = config_por_defecto();  // consigna 32, histeresis 1

  // Apagado: solo enciende por debajo de 31.0
  EstadoEntrada e = estado_base();
  e.calentador_encendido = false;

  e.temp_cultivo.valor = 31.5f;
  VERIFICAR(!decidir_calentador(e, cfg),
            "apagado a 31.5 C sigue apagado (dentro de la banda)");

  e.temp_cultivo.valor = 30.9f;
  VERIFICAR(decidir_calentador(e, cfg), "apagado a 30.9 C enciende");

  // Encendido: se mantiene hasta llegar a la consigna
  e.calentador_encendido = true;
  e.temp_cultivo.valor = 31.5f;
  VERIFICAR(decidir_calentador(e, cfg),
            "encendido a 31.5 C se mantiene (dentro de la banda)");

  e.temp_cultivo.valor = 32.0f;
  VERIFICAR(!decidir_calentador(e, cfg), "encendido a 32.0 C apaga");

  // Recorrido completo. La rampa sube de 30.0 a 32.2 y vuelve a bajar hasta
  // 31.0, que es justo el umbral de encendido: dentro de la banda no debe
  // haber ninguna conmutación de más. (Si bajara a 30.9 el calentador
  // volvería a encender, y eso sería correcto, no oscilación.)
  int transiciones = 0;
  bool encendido = false;
  const float rampa[] = {30.0f, 30.5f, 31.0f, 31.5f, 31.8f, 32.0f,
                         32.2f, 32.0f, 31.5f, 31.2f, 31.0f};
  for (float t : rampa) {
    EstadoEntrada p = estado_base();
    p.temp_cultivo.valor = t;
    p.calentador_encendido = encendido;
    const bool nuevo = decidir_calentador(p, cfg);
    if (nuevo != encendido) ++transiciones;
    encendido = nuevo;
  }
  VERIFICAR(transiciones == 2,
            "la rampa completa produce exactamente 2 transiciones");
  VERIFICAR(!encendido, "termina apagado tras bajar solo hasta el umbral");

  // El descenso dentro de la banda no debe conmutar ni una vez.
  int transiciones_banda = 0;
  encendido = false;  // viene de haber cortado en la consigna
  const float descenso[] = {31.9f, 31.7f, 31.5f, 31.3f, 31.1f};
  for (float t : descenso) {
    EstadoEntrada p = estado_base();
    p.temp_cultivo.valor = t;
    p.calentador_encendido = encendido;
    const bool nuevo = decidir_calentador(p, cfg);
    if (nuevo != encendido) ++transiciones_banda;
    encendido = nuevo;
  }
  VERIFICAR(transiciones_banda == 0,
            "bajar de 31.9 a 31.1 no conmuta el rele (esa es la banda)");
}

static void prueba_fotoperiodo() {
  std::printf("\nLuz: fotoperiodo\n");
  ConfigControl cfg = config_por_defecto();  // 06:00 a 22:00

  EstadoEntrada e = estado_base();
  e.minuto_del_dia = 6 * 60;
  VERIFICAR(decidir_luz(e, cfg), "encendida justo a las 06:00");

  e.minuto_del_dia = 6 * 60 - 1;
  VERIFICAR(!decidir_luz(e, cfg), "apagada a las 05:59");

  e.minuto_del_dia = 21 * 60 + 59;
  VERIFICAR(decidir_luz(e, cfg), "encendida a las 21:59");

  e.minuto_del_dia = 22 * 60;
  VERIFICAR(!decidir_luz(e, cfg), "apagada justo a las 22:00");

  e.minuto_del_dia = 3 * 60;
  VERIFICAR(!decidir_luz(e, cfg), "apagada a las 03:00");

  // Horario que cruza la medianoche: enciende 22:00, apaga 06:00.
  std::printf("\nLuz: cruce de medianoche (22:00 a 06:00)\n");
  cfg.luz_enciende_min = 22 * 60;
  cfg.luz_apaga_min = 6 * 60;

  e.minuto_del_dia = 23 * 60;
  VERIFICAR(decidir_luz(e, cfg), "encendida a las 23:00");

  e.minuto_del_dia = 0;
  VERIFICAR(decidir_luz(e, cfg), "encendida a las 00:00 (la medianoche exacta)");

  e.minuto_del_dia = 2 * 60;
  VERIFICAR(decidir_luz(e, cfg), "encendida a las 02:00");

  e.minuto_del_dia = 5 * 60 + 59;
  VERIFICAR(decidir_luz(e, cfg), "encendida a las 05:59");

  e.minuto_del_dia = 6 * 60;
  VERIFICAR(!decidir_luz(e, cfg), "apagada justo a las 06:00");

  e.minuto_del_dia = 12 * 60;
  VERIFICAR(!decidir_luz(e, cfg), "apagada al mediodia");

  e.minuto_del_dia = 21 * 60 + 59;
  VERIFICAR(!decidir_luz(e, cfg), "apagada a las 21:59");

  // Caso degenerado
  std::printf("\nLuz: casos limite\n");
  cfg.luz_enciende_min = 8 * 60;
  cfg.luz_apaga_min = 8 * 60;
  e.minuto_del_dia = 8 * 60;
  VERIFICAR(!decidir_luz(e, cfg), "enciende == apaga se trata como apagado");
}

static void prueba_luz_sin_hora() {
  std::printf("\nLuz: respaldo sin NTP\n");
  const ConfigControl cfg = config_por_defecto();  // 16 h encendida

  EstadoEntrada e = estado_base();
  e.hora_valida = false;
  e.minuto_del_dia = 3 * 60;  // se debe ignorar

  e.millis_ahora = 0;
  VERIFICAR(decidir_luz(e, cfg), "encendida al arrancar sin hora");

  e.millis_ahora = 15UL * 60UL * 60UL * 1000UL;  // 15 h
  VERIFICAR(decidir_luz(e, cfg), "sigue encendida a las 15 h de ciclo");

  e.millis_ahora = 16UL * 60UL * 60UL * 1000UL;  // 16 h
  VERIFICAR(!decidir_luz(e, cfg), "apaga a las 16 h de ciclo");

  e.millis_ahora = 23UL * 60UL * 60UL * 1000UL;
  VERIFICAR(!decidir_luz(e, cfg), "sigue apagada a las 23 h");

  e.millis_ahora = 25UL * 60UL * 60UL * 1000UL;  // 1 h del segundo ciclo
  VERIFICAR(decidir_luz(e, cfg), "vuelve a encender en el siguiente ciclo");
}

static void prueba_bomba() {
  std::printf("\nBomba\n");
  const ConfigControl cfg = config_por_defecto();

  EstadoEntrada e = estado_base();
  VERIFICAR(decidir_bomba(e, cfg), "corre de forma continua en operacion normal");

  e.modo_mantenimiento = true;
  e.bomba_parada_ms = 0;
  VERIFICAR(!decidir_bomba(e, cfg), "se puede parar en mantenimiento");

  e.bomba_parada_ms = cfg.bomba_paro_max_ms;
  VERIFICAR(decidir_bomba(e, cfg),
            "vuelve sola al llegar al tope de 2 h aunque siga en mantenimiento");
}

static void prueba_alarmas() {
  std::printf("\nAlarmas\n");
  const ConfigControl cfg = config_por_defecto();

  EstadoEntrada e = estado_base();
  e.temp_cultivo.valor = 32.0f;
  VERIFICAR(evaluar_alarmas(e, cfg) == ALARMA_NINGUNA,
            "estado sano no levanta ninguna alarma");

  // pH por debajo de 8.5: contaminación.
  e = estado_base();
  e.temp_cultivo.valor = 32.0f;
  e.ph.valor = 8.4f;
  VERIFICAR((evaluar_alarmas(e, cfg) & ALARMA_PH_BAJO) != 0,
            "pH de 8.4 levanta ALARMA_PH_BAJO");

  e.ph.valor = 8.5f;
  VERIFICAR((evaluar_alarmas(e, cfg) & ALARMA_PH_BAJO) == 0,
            "pH de 8.5 exacto todavia no alarma");

  e.ph.valor = 7.0f;
  e.ph.valida = false;
  VERIFICAR((evaluar_alarmas(e, cfg) & ALARMA_PH_BAJO) == 0,
            "un pH invalido no dispara falsa alarma de contaminacion");

  // Temperatura fuera de rango
  e = estado_base();
  e.temp_cultivo.valor = 24.0f;
  VERIFICAR((evaluar_alarmas(e, cfg) & ALARMA_TEMP_FUERA) != 0,
            "24 C levanta ALARMA_TEMP_FUERA");

  e.temp_cultivo.valor = 39.0f;
  const uint8_t a = evaluar_alarmas(e, cfg);
  VERIFICAR((a & ALARMA_TEMP_FUERA) != 0 && (a & ALARMA_SOBRETEMP) != 0,
            "39 C levanta TEMP_FUERA y SOBRETEMP a la vez");

  // Sensor muerto
  e = estado_base();
  e.temp_cultivo.valida = false;
  VERIFICAR((evaluar_alarmas(e, cfg) & ALARMA_SENSOR_TEMP) != 0,
            "sensor de temperatura invalido levanta ALARMA_SENSOR_TEMP");

  // Sin hora
  e = estado_base();
  e.temp_cultivo.valor = 32.0f;
  e.hora_valida = false;
  VERIFICAR((evaluar_alarmas(e, cfg) & ALARMA_SIN_HORA) != 0,
            "sin NTP levanta ALARMA_SIN_HORA");

  // Bomba parada de más
  e = estado_base();
  e.temp_cultivo.valor = 32.0f;
  e.bomba_encendida = false;
  e.bomba_parada_ms = cfg.bomba_paro_max_ms;
  VERIFICAR((evaluar_alarmas(e, cfg) & ALARMA_BOMBA_PARADA) != 0,
            "bomba parada 2 h levanta ALARMA_BOMBA_PARADA");
}

static void prueba_texto_alarmas() {
  std::printf("\nTexto de alarmas para el CSV\n");
  char buf[64];

  alarmas_a_texto(ALARMA_NINGUNA, buf, sizeof(buf));
  VERIFICAR(std::strcmp(buf, "OK") == 0, "sin alarmas escribe \"OK\"");

  alarmas_a_texto(ALARMA_PH_BAJO, buf, sizeof(buf));
  VERIFICAR(std::strcmp(buf, "PH") == 0, "una alarma escribe su nombre");

  alarmas_a_texto(ALARMA_PH_BAJO | ALARMA_SOBRETEMP, buf, sizeof(buf));
  VERIFICAR(std::strcmp(buf, "PH|SOBRETEMP") == 0,
            "dos alarmas se separan con |");

  // No debe desbordar un buffer chico.
  char chico[6];
  alarmas_a_texto(ALARMA_PH_BAJO | ALARMA_SOBRETEMP | ALARMA_BOMBA_PARADA,
                  chico, sizeof(chico));
  VERIFICAR(std::strlen(chico) < sizeof(chico),
            "trunca sin desbordar un buffer de 6 bytes");
}

int main() {
  std::printf("Pruebas de la logica de control del pulmon de microalgas\n");
  std::printf("========================================================\n");

  prueba_calentador_enclavamientos();
  prueba_calentador_histeresis();
  prueba_fotoperiodo();
  prueba_luz_sin_hora();
  prueba_bomba();
  prueba_alarmas();
  prueba_texto_alarmas();

  std::printf("\n========================================================\n");
  if (fallas == 0) {
    std::printf("TODO BIEN: %d verificaciones pasaron.\n", corridas);
    return 0;
  }
  std::printf("FALLARON %d de %d verificaciones.\n", fallas, corridas);
  return 1;
}
