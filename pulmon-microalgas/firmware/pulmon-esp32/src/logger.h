// Registro a microSD en el mismo formato CSV que lee analisis/analizar_log.py.

#ifndef PULMON_LOGGER_H
#define PULMON_LOGGER_H

#include <stdint.h>

#include "sensors.h"

namespace pulmon {

struct EstadoReles {
  bool luz;
  bool bomba;
  bool calentador;
};

// Monta la microSD y escribe el encabezado si el archivo es nuevo.
// Devuelve false si no hay tarjeta: el sistema sigue funcionando sin registro,
// porque quedarse sin bitácora no es razón para dejar el cultivo sin control.
bool registro_iniciar();

bool registro_disponible();

// Escribe un renglón. El timestamp sale de la hora del sistema si hay NTP; si
// no, se escriben los segundos desde el arranque, y el análisis posterior lo
// nota porque no son una fecha.
void registro_escribir(const Lecturas& l, const EstadoReles& reles,
                       uint8_t alarmas, bool hora_valida);

// Nombre del archivo y su tamaño, para el dashboard.
const char* registro_archivo();
uint32_t registro_tamano();

}  // namespace pulmon

#endif  // PULMON_LOGGER_H
