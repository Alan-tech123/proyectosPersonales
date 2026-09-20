#include "logger.h"

#include <Arduino.h>
#include <SD.h>
#include <SPI.h>
#include <time.h>

#include "config.h"
#include "control.h"

namespace pulmon {
namespace {

bool g_disponible = false;

// Mismo orden de columnas que espera analisis/analizar_log.py y que documenta
// docs/08-bitacora.md. Si cambias esto, cambia los dos.
const char* kEncabezado =
    "timestamp,co2_ppm,temp_c,rh_pct,temp_cultivo_c,lux,ph,"
    "rele_luz,rele_bomba,rele_calentador,flags";

// Un campo inválido se escribe vacío, no como cero: el script descarta los
// vacíos, mientras que un cero contaminaría los promedios.
void campo(char* destino, size_t tam, const Lectura& l, uint8_t decimales) {
  if (!l.valida) {
    destino[0] = '\0';
    return;
  }
  snprintf(destino, tam, "%.*f", decimales, l.valor);
}

}  // namespace

bool registro_iniciar() {
  if (!SD.begin(PIN_SD_CS)) {
    Serial.println("[registro] no hay microSD: se sigue sin bitacora");
    g_disponible = false;
    return false;
  }

  const bool nuevo = !SD.exists(ARCHIVO_REGISTRO);
  File f = SD.open(ARCHIVO_REGISTRO, FILE_APPEND);
  if (!f) {
    Serial.println("[registro] no pude abrir el archivo");
    g_disponible = false;
    return false;
  }
  if (nuevo) {
    f.println(kEncabezado);
    Serial.printf("[registro] archivo nuevo: %s\n", ARCHIVO_REGISTRO);
  }
  f.close();

  g_disponible = true;
  return true;
}

bool registro_disponible() { return g_disponible; }

void registro_escribir(const Lecturas& l, const EstadoReles& reles,
                       uint8_t alarmas, bool hora_valida) {
  if (!g_disponible) return;

  File f = SD.open(ARCHIVO_REGISTRO, FILE_APPEND);
  if (!f) {
    // La tarjeta se desconectó en caliente. Se marca no disponible para no
    // intentarlo cada minuto durante semanas.
    Serial.println("[registro] se perdio la microSD");
    g_disponible = false;
    return;
  }

  char marca[32];
  if (hora_valida) {
    time_t ahora = time(nullptr);
    struct tm tm_local;
    localtime_r(&ahora, &tm_local);
    strftime(marca, sizeof(marca), "%Y-%m-%dT%H:%M:%S", &tm_local);
  } else {
    // Sin NTP se escriben segundos desde el arranque. El script lo interpreta
    // como epoch, lo que da una fecha de 1970 y deja claro que no hubo hora.
    snprintf(marca, sizeof(marca), "%lu", millis() / 1000UL);
  }

  char co2[16], temp[16], hr[16], tcult[16], lux[16], ph[16];
  campo(co2, sizeof(co2), l.co2_entrada, 0);
  campo(temp, sizeof(temp), l.temp_aire, 1);
  campo(hr, sizeof(hr), l.humedad, 0);
  campo(tcult, sizeof(tcult), l.temp_cultivo, 2);
  campo(lux, sizeof(lux), l.lux, 0);
  campo(ph, sizeof(ph), l.ph, 2);

  char flags[48];
  alarmas_a_texto(alarmas, flags, sizeof(flags));

  char linea[192];
  snprintf(linea, sizeof(linea), "%s,%s,%s,%s,%s,%s,%s,%d,%d,%d,%s", marca, co2,
           temp, hr, tcult, lux, ph, reles.luz ? 1 : 0, reles.bomba ? 1 : 0,
           reles.calentador ? 1 : 0, flags);

  f.println(linea);
  f.close();
}

const char* registro_archivo() { return ARCHIVO_REGISTRO; }

uint32_t registro_tamano() {
  if (!g_disponible) return 0;
  File f = SD.open(ARCHIVO_REGISTRO, FILE_READ);
  if (!f) return 0;
  const uint32_t tam = f.size();
  f.close();
  return tam;
}

}  // namespace pulmon
