// Lectura de sensores.
//
// Toda lectura sale envuelta en pulmon::Lectura, con bandera de validez y
// antigüedad. Un sensor que no responde devuelve valida=false, nunca un cero:
// un cero se parece demasiado a "hace mucho frío" y encendería el calentador
// indefinidamente.

#ifndef PULMON_SENSORS_H
#define PULMON_SENSORS_H

#include <stdint.h>

#include "control.h"

namespace pulmon {

struct Lecturas {
  Lectura co2_entrada;   // ppm, aire del cuarto (SCD4x en el bus I2C 0)
  Lectura co2_salida;    // ppm, tras el burbujeo (SCD4x en el bus I2C 1)
  Lectura temp_aire;     // °C, del SCD4x de entrada
  Lectura humedad;       // %HR, del SCD4x de entrada
  Lectura temp_cultivo;  // °C, DS18B20 sumergido
  Lectura lux;           // BH1750
  Lectura ph;            // sonda analógica, indicativa
};

// Inicializa los dos buses I2C y todos los sensores presentes.
// Devuelve false si falló alguno; el sistema igual arranca, en modo degradado,
// porque un BH1750 muerto no es razón para dejar el cultivo sin bomba.
bool sensores_iniciar();

// Llamar seguido desde el loop. Respeta los tiempos propios de cada sensor
// (el SCD4x entrega dato nuevo cada 5 s) y no bloquea.
void sensores_actualizar(uint32_t ahora_ms);

const Lecturas& sensores_lecturas();

// Diferencia entrada menos salida, ya con el offset de calibración cruzada
// aplicado. Solo tiene sentido con dos sensores; ver docs/06 §5.
Lectura sensores_delta_co2();

// Calibración cruzada: promedia la diferencia entre ambos sensores durante
// los segundos indicados, con los dos respirando el mismo aire, y guarda el
// offset. Ver docs/06-protocolo-medicion-co2.md §5.
void sensores_calibrar_cruzado(uint32_t segundos);
bool sensores_calibrando();
float sensores_offset_co2();

}  // namespace pulmon

#endif  // PULMON_SENSORS_H
