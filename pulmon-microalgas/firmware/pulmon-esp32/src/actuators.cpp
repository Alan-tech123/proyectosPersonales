#include "actuators.h"

#include <Arduino.h>

namespace pulmon {

void Rele::iniciar(uint8_t pin, bool activo_bajo, uint32_t min_on_ms,
                   uint32_t min_off_ms, uint32_t ahora_ms) {
  pin_ = pin;
  activo_bajo_ = activo_bajo;
  min_on_ms_ = min_on_ms;
  min_off_ms_ = min_off_ms;
  encendido_ = false;
  desde_ms_ = ahora_ms;

  // El orden importa: primero se fija el nivel en el latch de salida y después
  // se declara el pin como salida. Al revés, el pin pasa por el estado por
  // defecto y el relé da un chasquido al encender el equipo.
  digitalWrite(pin_, activo_bajo_ ? HIGH : LOW);
  pinMode(pin_, OUTPUT);
  digitalWrite(pin_, activo_bajo_ ? HIGH : LOW);
}

void Rele::escribir_(bool encendido) {
  if (pin_ == 255) return;
  const bool nivel = activo_bajo_ ? !encendido : encendido;
  digitalWrite(pin_, nivel ? HIGH : LOW);
}

bool Rele::pedir(bool deseado, uint32_t ahora_ms) {
  if (pin_ == 255) return false;
  if (deseado == encendido_) return encendido_;

  // La resta de uint32_t se comporta bien cuando millis() da la vuelta
  // (a los ~49.7 días), así que no hace falta tratarlo aparte.
  const uint32_t transcurrido = ahora_ms - desde_ms_;
  const uint32_t minimo = encendido_ ? min_on_ms_ : min_off_ms_;
  if (transcurrido < minimo) return encendido_;

  encendido_ = deseado;
  desde_ms_ = ahora_ms;
  escribir_(encendido_);
  return encendido_;
}

void Rele::apagar_ya() {
  if (pin_ == 255) return;
  encendido_ = false;
  escribir_(false);
}

}  // namespace pulmon
