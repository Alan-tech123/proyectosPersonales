#include "webserver.h"

#include <Arduino.h>
#include <ArduinoJson.h>
#include <ESPmDNS.h>
#include <LittleFS.h>
#include <SD.h>
#include <WebServer.h>
#include <WiFi.h>

#include "config.h"
#include "control.h"

namespace pulmon {
namespace {

WebServer g_servidor(80);
bool g_conectado = false;
bool g_fs_montado = false;
bool g_mantenimiento_pedido = false;

// Copia del último estado publicado. Se sirve tal cual en /api/state.
Lecturas g_lecturas;
EstadoReles g_reles = {false, false, false};
uint8_t g_alarmas = 0;
bool g_mantenimiento = false;

void agregar_lectura(JsonObject obj, const char* nombre, const Lectura& l) {
  JsonObject o = obj[nombre].to<JsonObject>();
  if (l.valida) {
    o["v"] = l.valor;
  } else {
    o["v"] = nullptr;  // null, no 0: el dashboard lo muestra como "--"
  }
  o["ok"] = l.valida;
  o["edad_s"] = l.edad_ms / 1000;
}

void manejar_estado() {
  JsonDocument doc;

  JsonObject s = doc["sensores"].to<JsonObject>();
  agregar_lectura(s, "co2_entrada", g_lecturas.co2_entrada);
  agregar_lectura(s, "co2_salida", g_lecturas.co2_salida);
  agregar_lectura(s, "temp_aire", g_lecturas.temp_aire);
  agregar_lectura(s, "humedad", g_lecturas.humedad);
  agregar_lectura(s, "temp_cultivo", g_lecturas.temp_cultivo);
  agregar_lectura(s, "lux", g_lecturas.lux);
  agregar_lectura(s, "ph", g_lecturas.ph);
  agregar_lectura(s, "delta_co2", sensores_delta_co2());

  JsonObject r = doc["reles"].to<JsonObject>();
  r["luz"] = g_reles.luz;
  r["bomba"] = g_reles.bomba;
  r["calentador"] = g_reles.calentador;

  char flags[48];
  alarmas_a_texto(g_alarmas, flags, sizeof(flags));
  doc["alarmas"] = flags;
  doc["alarmas_bits"] = g_alarmas;
  doc["mantenimiento"] = g_mantenimiento;
  doc["calibrando"] = sensores_calibrando();
  doc["offset_co2"] = sensores_offset_co2();
  doc["uptime_s"] = millis() / 1000;
  doc["registro"] = registro_disponible();
  doc["registro_bytes"] = registro_tamano();
  doc["rssi"] = WiFi.RSSI();

  String salida;
  serializeJson(doc, salida);
  g_servidor.send(200, "application/json", salida);
}

void manejar_historial() {
  if (!registro_disponible()) {
    g_servidor.send(503, "text/plain", "No hay microSD montada.\n");
    return;
  }
  File f = SD.open(registro_archivo(), FILE_READ);
  if (!f) {
    g_servidor.send(500, "text/plain", "No pude abrir el registro.\n");
    return;
  }
  g_servidor.sendHeader("Content-Disposition",
                        "attachment; filename=\"pulmon.csv\"");
  g_servidor.streamFile(f, "text/csv");
  f.close();
}

void manejar_calibrar() {
  uint32_t segundos = 3600;  // una hora, como pide docs/06 §5
  if (g_servidor.hasArg("segundos")) {
    segundos = static_cast<uint32_t>(g_servidor.arg("segundos").toInt());
    if (segundos < 60) segundos = 60;
    if (segundos > 7200) segundos = 7200;
  }
  sensores_calibrar_cruzado(segundos);
  g_servidor.send(200, "application/json", "{\"ok\":true}");
}

void manejar_mantenimiento() {
  g_mantenimiento_pedido = true;
  g_servidor.send(200, "application/json", "{\"ok\":true}");
}

void manejar_raiz() {
  if (!g_fs_montado) {
    g_servidor.send(200, "text/html",
                    "<h1>Pulmon de microalgas</h1><p>El dashboard no esta "
                    "grabado. Corre <code>pio run -t uploadfs</code>.</p>"
                    "<p>La API sigue en <a href=\"/api/state\">/api/state</a>.</p>");
    return;
  }
  File f = LittleFS.open("/index.html", "r");
  if (!f) {
    g_servidor.send(404, "text/plain", "index.html no esta en LittleFS\n");
    return;
  }
  g_servidor.streamFile(f, "text/html");
  f.close();
}

}  // namespace

bool web_iniciar() {
  g_fs_montado = LittleFS.begin(true);
  if (!g_fs_montado) Serial.println("[web] no pude montar LittleFS");

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  WiFi.setAutoReconnect(true);

  // Espera acotada. Si no hay red, seguimos: el control es local.
  const uint32_t limite = millis() + 15000;
  while (WiFi.status() != WL_CONNECTED && millis() < limite) {
    delay(250);
  }

  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("[web] sin WiFi; el control sigue corriendo local");
    g_conectado = false;
    return false;
  }

  Serial.printf("[web] conectado, http://%s/\n", WiFi.localIP().toString().c_str());
  if (MDNS.begin(NOMBRE_MDNS)) {
    Serial.printf("[web] tambien en http://%s.local/\n", NOMBRE_MDNS);
  }

  g_servidor.on("/", HTTP_GET, manejar_raiz);
  g_servidor.on("/api/state", HTTP_GET, manejar_estado);
  g_servidor.on("/api/history.csv", HTTP_GET, manejar_historial);
  g_servidor.on("/api/calibrar", HTTP_POST, manejar_calibrar);
  g_servidor.on("/api/mantenimiento", HTTP_POST, manejar_mantenimiento);
  g_servidor.serveStatic("/estilo.css", LittleFS, "/estilo.css");
  g_servidor.onNotFound([]() { g_servidor.send(404, "text/plain", "No existe\n"); });
  g_servidor.begin();

  g_conectado = true;
  return true;
}

void web_atender() {
  if (!g_conectado) return;
  g_servidor.handleClient();
}

void web_publicar_estado(const Lecturas& l, const EstadoReles& reles,
                         uint8_t alarmas, bool modo_mantenimiento) {
  g_lecturas = l;
  g_reles = reles;
  g_alarmas = alarmas;
  g_mantenimiento = modo_mantenimiento;
}

bool web_conectado() { return g_conectado && WiFi.status() == WL_CONNECTED; }
bool web_mantenimiento_pedido() { return g_mantenimiento_pedido; }
void web_limpiar_mantenimiento() { g_mantenimiento_pedido = false; }

}  // namespace pulmon
