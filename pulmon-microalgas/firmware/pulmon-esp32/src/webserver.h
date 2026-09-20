// Servidor web local: dashboard y API de solo lectura (más dos acciones).
//
// El WiFi es telemetría. Nada de lo que hay aquí participa en las decisiones
// de control: si la red se cae, el reactor sigue operando igual.

#ifndef PULMON_WEBSERVER_H
#define PULMON_WEBSERVER_H

#include <stdint.h>

#include "logger.h"
#include "sensors.h"

namespace pulmon {

// Conecta el WiFi sin bloquear más de unos segundos y levanta el servidor.
// Devuelve false si no hubo red; el resto del sistema no se entera.
bool web_iniciar();

// Atiende peticiones pendientes. Llamar desde el loop.
void web_atender();

// Le pasa al servidor el estado del último ciclo, para /api/state.
void web_publicar_estado(const Lecturas& l, const EstadoReles& reles,
                         uint8_t alarmas, bool modo_mantenimiento);

bool web_conectado();
bool web_mantenimiento_pedido();
void web_limpiar_mantenimiento();

}  // namespace pulmon

#endif  // PULMON_WEBSERVER_H
