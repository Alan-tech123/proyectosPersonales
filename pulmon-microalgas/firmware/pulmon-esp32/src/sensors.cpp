#include "sensors.h"

#include <Arduino.h>
#include <BH1750.h>
#include <DallasTemperature.h>
#include <OneWire.h>
#include <SensirionI2CScd4x.h>
#include <Wire.h>

#include "config.h"

namespace pulmon {
namespace {

// El SCD4x entrega una medición nueva cada 5 s; pedirla más seguido solo
// devuelve la anterior.
constexpr uint32_t kIntervaloScd4xMs = 5000;
constexpr uint32_t kIntervaloDs18b20Ms = 2000;
constexpr uint32_t kIntervaloLuxMs = 2000;
constexpr uint32_t kIntervaloPhMs = 1000;

constexpr uint8_t kMuestrasMediana = 5;

SensirionI2CScd4x g_scd_entrada;
SensirionI2CScd4x g_scd_salida;
OneWire g_onewire(PIN_DS18B20);
DallasTemperature g_ds18b20(&g_onewire);
BH1750 g_bh1750;

Lecturas g_lecturas;

bool g_hay_scd_entrada = false;
bool g_hay_scd_salida = false;
bool g_hay_ds18b20 = false;
bool g_hay_bh1750 = false;

uint32_t g_ultimo_scd_ms = 0;
uint32_t g_ultimo_ds_ms = 0;
uint32_t g_ultimo_lux_ms = 0;
uint32_t g_ultimo_ph_ms = 0;

float g_offset_co2 = 0.0f;
uint32_t g_calibracion_hasta_ms = 0;
double g_calibracion_suma = 0.0;
uint32_t g_calibracion_n = 0;

// Mediana de 5 para el ADC del pH, que trae mucho ruido de la fuente
// conmutada y de los relés. La mediana rechaza el pico aislado; un promedio
// no.
float mediana(float* v, uint8_t n) {
  for (uint8_t i = 1; i < n; ++i) {
    const float clave = v[i];
    int8_t j = static_cast<int8_t>(i) - 1;
    while (j >= 0 && v[j] > clave) {
      v[j + 1] = v[j];
      --j;
    }
    v[j + 1] = clave;
  }
  return v[n / 2];
}

void marcar_valida(Lectura& l, float valor, uint32_t ahora_ms) {
  l.valor = valor;
  l.valida = true;
  l.edad_ms = 0;
  (void)ahora_ms;
}

// Envejece las lecturas que no se refrescaron en esta pasada. control.cpp usa
// la edad para descartar un sensor que dejó de actualizarse aunque el último
// valor siga ahí.
void envejecer(Lectura& l, uint32_t delta_ms) {
  if (l.valida) l.edad_ms += delta_ms;
}

bool iniciar_scd4x(SensirionI2CScd4x& scd, TwoWire& bus, const char* etiqueta) {
  scd.begin(bus);

  // Puede venir midiendo de un arranque anterior; hay que pararlo para poder
  // configurarlo.
  scd.stopPeriodicMeasurement();
  delay(500);

  uint16_t error = scd.setSensorAltitude(ALTITUD_METROS);
  if (error != 0) {
    Serial.printf("[sensores] %s: no acepto la altitud (error %u)\n", etiqueta, error);
    return false;
  }
  Serial.printf("[sensores] %s: altitud fijada en %d m\n", etiqueta, ALTITUD_METROS);

  error = scd.startPeriodicMeasurement();
  if (error != 0) {
    Serial.printf("[sensores] %s: no arranco la medicion (error %u)\n", etiqueta, error);
    return false;
  }
  return true;
}

bool leer_scd4x(SensirionI2CScd4x& scd, uint16_t& co2, float& temp, float& hr) {
  bool listo = false;
  if (scd.getDataReadyFlag(listo) != 0 || !listo) return false;
  if (scd.readMeasurement(co2, temp, hr) != 0) return false;
  // El SCD4x devuelve 0 ppm cuando la medición no es válida.
  return co2 != 0;
}

}  // namespace

bool sensores_iniciar() {
  bool todo_bien = true;

  // Bus 0: SCD4x de entrada (0x62) + BH1750 (0x23). Direcciones distintas,
  // conviven sin problema.
  Wire.begin(PIN_I2C0_SDA, PIN_I2C0_SCL);
  g_hay_scd_entrada = iniciar_scd4x(g_scd_entrada, Wire, "CO2 entrada");
  todo_bien &= g_hay_scd_entrada;

  // Bus 1: el segundo SCD4x. Va aparte porque su dirección I2C es fija en
  // 0x62 y dos no caben en el mismo bus sin multiplexor.
#if USAR_CO2_SALIDA
  Wire1.begin(PIN_I2C1_SDA, PIN_I2C1_SCL);
  g_hay_scd_salida = iniciar_scd4x(g_scd_salida, Wire1, "CO2 salida");
  todo_bien &= g_hay_scd_salida;
#endif

  g_hay_bh1750 = g_bh1750.begin(BH1750::CONTINUOUS_HIGH_RES_MODE, 0x23, &Wire);
  if (!g_hay_bh1750) {
    Serial.println("[sensores] BH1750 no responde");
    todo_bien = false;
  }

  g_ds18b20.begin();
  g_ds18b20.setWaitForConversion(false);  // no bloquear el loop
  g_hay_ds18b20 = g_ds18b20.getDeviceCount() > 0;
  if (!g_hay_ds18b20) {
    Serial.println("[sensores] DS18B20 no encontrado: revisa la resistencia de 4.7k");
    todo_bien = false;
  } else {
    g_ds18b20.requestTemperatures();
  }

  analogSetPinAttenuation(PIN_PH_ADC, ADC_11db);  // rango util hasta ~2.5 V

  return todo_bien;
}

void sensores_actualizar(uint32_t ahora_ms) {
  static uint32_t anterior_ms = 0;
  const uint32_t delta = ahora_ms - anterior_ms;
  anterior_ms = ahora_ms;

  envejecer(g_lecturas.co2_entrada, delta);
  envejecer(g_lecturas.co2_salida, delta);
  envejecer(g_lecturas.temp_aire, delta);
  envejecer(g_lecturas.humedad, delta);
  envejecer(g_lecturas.temp_cultivo, delta);
  envejecer(g_lecturas.lux, delta);
  envejecer(g_lecturas.ph, delta);

  // --- SCD4x ---
  if (ahora_ms - g_ultimo_scd_ms >= kIntervaloScd4xMs) {
    g_ultimo_scd_ms = ahora_ms;

    if (g_hay_scd_entrada) {
      uint16_t co2 = 0;
      float t = 0, hr = 0;
      if (leer_scd4x(g_scd_entrada, co2, t, hr)) {
        marcar_valida(g_lecturas.co2_entrada, static_cast<float>(co2), ahora_ms);
        marcar_valida(g_lecturas.temp_aire, t, ahora_ms);
        marcar_valida(g_lecturas.humedad, hr, ahora_ms);
      }
    }
    if (g_hay_scd_salida) {
      uint16_t co2 = 0;
      float t = 0, hr = 0;
      if (leer_scd4x(g_scd_salida, co2, t, hr)) {
        marcar_valida(g_lecturas.co2_salida, static_cast<float>(co2), ahora_ms);
      }
    }

    // Calibración cruzada en curso: acumula la diferencia entre ambos
    // sensores respirando el mismo aire.
    if (g_calibracion_hasta_ms != 0) {
      if (static_cast<int32_t>(ahora_ms - g_calibracion_hasta_ms) >= 0) {
        if (g_calibracion_n > 0) {
          g_offset_co2 = static_cast<float>(g_calibracion_suma / g_calibracion_n);
          Serial.printf("[sensores] offset de calibracion cruzada: %.1f ppm (n=%u)\n",
                        g_offset_co2, g_calibracion_n);
        }
        g_calibracion_hasta_ms = 0;
      } else if (g_lecturas.co2_entrada.valida && g_lecturas.co2_salida.valida) {
        g_calibracion_suma += g_lecturas.co2_salida.valor - g_lecturas.co2_entrada.valor;
        ++g_calibracion_n;
      }
    }
  }

  // --- DS18B20 ---
  if (g_hay_ds18b20 && ahora_ms - g_ultimo_ds_ms >= kIntervaloDs18b20Ms) {
    g_ultimo_ds_ms = ahora_ms;
    const float t = g_ds18b20.getTempCByIndex(0);
    // -127 es el código de "desconectado" de la librería; 85 es el valor de
    // arranque en frío del propio chip y no es una temperatura real.
    if (t > -55.0f && t < 125.0f && t != 85.0f) {
      marcar_valida(g_lecturas.temp_cultivo, t, ahora_ms);
    } else {
      g_lecturas.temp_cultivo.valida = false;
    }
    g_ds18b20.requestTemperatures();  // dispara la siguiente conversión
  }

  // --- BH1750 ---
  if (g_hay_bh1750 && ahora_ms - g_ultimo_lux_ms >= kIntervaloLuxMs) {
    g_ultimo_lux_ms = ahora_ms;
    const float lux = g_bh1750.readLightLevel();
    if (lux >= 0.0f) {
      marcar_valida(g_lecturas.lux, lux, ahora_ms);
    } else {
      g_lecturas.lux.valida = false;
    }
  }

  // --- pH ---
  if (ahora_ms - g_ultimo_ph_ms >= kIntervaloPhMs) {
    g_ultimo_ph_ms = ahora_ms;
    float muestras[kMuestrasMediana];
    for (uint8_t i = 0; i < kMuestrasMediana; ++i) {
      muestras[i] = static_cast<float>(analogReadMilliVolts(PIN_PH_ADC));
    }
    const float mv = mediana(muestras, kMuestrasMediana);

    // 0 mV o el tope de escala significan sonda desconectada, no pH extremo.
    if (mv > 50.0f && mv < 3200.0f) {
      const float ph = 7.0f + (mv - PH_MV_EN_7) / PH_MV_POR_UNIDAD;
      if (ph > 0.0f && ph < 14.0f) {
        marcar_valida(g_lecturas.ph, ph, ahora_ms);
      } else {
        g_lecturas.ph.valida = false;
      }
    } else {
      g_lecturas.ph.valida = false;
    }
  }
}

const Lecturas& sensores_lecturas() { return g_lecturas; }

Lectura sensores_delta_co2() {
  Lectura d;
  if (!g_lecturas.co2_entrada.valida || !g_lecturas.co2_salida.valida) {
    d.valida = false;
    return d;
  }
  // Entrada menos salida: positivo significa que el cultivo consumió CO2.
  d.valor = g_lecturas.co2_entrada.valor - (g_lecturas.co2_salida.valor - g_offset_co2);
  d.valida = true;
  d.edad_ms = g_lecturas.co2_entrada.edad_ms > g_lecturas.co2_salida.edad_ms
                  ? g_lecturas.co2_entrada.edad_ms
                  : g_lecturas.co2_salida.edad_ms;
  return d;
}

void sensores_calibrar_cruzado(uint32_t segundos) {
  g_calibracion_suma = 0.0;
  g_calibracion_n = 0;
  g_calibracion_hasta_ms = millis() + segundos * 1000UL;
  Serial.printf("[sensores] calibracion cruzada durante %u s: pon los dos "
                "sensores en el mismo aire\n", segundos);
}

bool sensores_calibrando() { return g_calibracion_hasta_ms != 0; }

float sensores_offset_co2() { return g_offset_co2; }

}  // namespace pulmon
