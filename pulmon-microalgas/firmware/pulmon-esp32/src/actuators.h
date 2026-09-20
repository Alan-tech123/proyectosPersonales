// Manejo de relés con tiempos mínimos de encendido y apagado.
//
// Dos reglas que no se negocian:
//   - todos los relés arrancan APAGADOS, y vuelven a apagado tras un reinicio
//     o un disparo del watchdog;
//   - un relé no conmuta antes de cumplir su tiempo mínimo en el estado
//     actual, para que un sensor con ruido no lo haga castañear.

#ifndef PULMON_ACTUATORS_H
#define PULMON_ACTUATORS_H

#include <stdint.h>

namespace pulmon {

class Rele {
 public:
  // Deja el pin en estado inactivo ANTES de configurarlo como salida, para que
  // no haya un pulso de arranque que cierre el contacto por un instante.
  void iniciar(uint8_t pin, bool activo_bajo, uint32_t min_on_ms,
               uint32_t min_off_ms, uint32_t ahora_ms);

  // Pide un estado. Devuelve el estado real, que puede diferir del pedido si
  // todavía no se cumple el tiempo mínimo.
  bool pedir(bool deseado, uint32_t ahora_ms);

  // Apaga de inmediato, sin respetar el tiempo mínimo. Solo para paro de
  // emergencia y para el apagado ordenado al reiniciar.
  void apagar_ya();

  bool encendido() const { return encendido_; }
  uint32_t ms_en_estado(uint32_t ahora_ms) const { return ahora_ms - desde_ms_; }

 private:
  void escribir_(bool encendido);

  uint8_t pin_ = 255;
  bool activo_bajo_ = true;
  bool encendido_ = false;
  uint32_t min_on_ms_ = 0;
  uint32_t min_off_ms_ = 0;
  uint32_t desde_ms_ = 0;
};

}  // namespace pulmon

#endif  // PULMON_ACTUATORS_H
