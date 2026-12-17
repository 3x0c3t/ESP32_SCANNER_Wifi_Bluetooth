#include "WebServerManager.h"

#include <Arduino.h>
#include <WebServer.h>

#include "Config.h"
#include "WebPage.h"
#include "WifiScanner.h"
#include "BleScanner.h"

static WebServer server(WEB_SERVER_PORT);

static void handleRoot() {
  const String page = buildWebPage();
  server.send(200, "text/html; charset=utf-8", page);
}

static void handleWifiApi() {
  const String json = scanWifiNetworks();
  server.sendHeader("Cache-Control", "no-store");
  server.send(200, "application/json; charset=utf-8", json);
}

static void handleBleApi() {
  const String json = scanBleDevices();
  server.sendHeader("Cache-Control", "no-store");
  server.send(200, "application/json; charset=utf-8", json);
}

static void handleNotFound() {
  server.send(404, "text/plain; charset=utf-8", "404 - Route inconnue");
}

void initWebServer() {
  server.on("/", HTTP_GET, handleRoot);
  server.on("/api/wifi", HTTP_GET, handleWifiApi);
  server.on("/api/ble", HTTP_GET, handleBleApi);
  server.onNotFound(handleNotFound);

  server.begin();
  Serial.printf("[HTTP] Serveur démarré sur le port %u\n", WEB_SERVER_PORT);
}

void handleWebServerClient() {
  server.handleClient();
}
