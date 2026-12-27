#include "WebServerManager.h"

#include <Arduino.h>
#include <WebServer.h>

#include "Config.h"
#include "WebPage.h"
#include "ScanManager.h"

static WebServer server(WEB_SERVER_PORT);

// =========================================================
// ROOT
// =========================================================

static void handleRoot() {

    const String page = buildWebPage();

    server.send(
        200,
        "text/html; charset=utf-8",
        page
    );
}

// =========================================================
// WIFI RESULTS
// =========================================================

static void handleWifiApi() {

    server.sendHeader("Cache-Control", "no-store");

    server.send(
        200,
        "application/json; charset=utf-8",
        getWifiScanResults()
    );
}

// =========================================================
// BLE RESULTS
// =========================================================

static void handleBleApi() {

    server.sendHeader("Cache-Control", "no-store");

    server.send(
        200,
        "application/json; charset=utf-8",
        getBleScanResults()
    );
}

// =========================================================
// MANUAL WIFI SCAN
// =========================================================

static void handleWifiScan() {

    runWifiScanNow();

    server.send(
        200,
        "application/json; charset=utf-8",
        getWifiScanResults()
    );
}

// =========================================================
// MANUAL BLE SCAN
// =========================================================

static void handleBleScan() {

    runBleScanNow();

    server.send(
        200,
        "application/json; charset=utf-8",
        getBleScanResults()
    );
}

// =========================================================
// GET SETTINGS
// =========================================================

static void handleGetSettings() {

    server.send(
        200,
        "application/json; charset=utf-8",
        getScanSettingsJSON()
    );
}

// =========================================================
// UPDATE SETTINGS
// =========================================================

static void handleUpdateSettings() {

    if (
        !server.hasArg("wifiEnabled") ||
        !server.hasArg("wifiInterval") ||
        !server.hasArg("bleEnabled") ||
        !server.hasArg("bleInterval")
    ) {

        server.send(
            400,
            "application/json",
            "{\"error\":\"Parametres manquants\"}"
        );

        return;
    }

    String wifiValue = server.arg("wifiInterval");
    String bleValue = server.arg("bleInterval");

    // Vérification des valeurs numériques
    if (
        wifiValue.length() == 0 ||
        bleValue.length() == 0
    ) {

        server.send(
            400,
            "application/json",
            "{\"error\":\"Intervalle invalide\"}"
        );

        return;
    }

    for (size_t i = 0; i < wifiValue.length(); i++) {
        if (!isDigit(wifiValue[i])) {
            server.send(400, "application/json",
                        "{\"error\":\"Intervalle WiFi invalide\"}");
            return;
        }
    }

    for (size_t i = 0; i < bleValue.length(); i++) {
        if (!isDigit(bleValue[i])) {
            server.send(400, "application/json",
                        "{\"error\":\"Intervalle BLE invalide\"}");
            return;
        }
    }

    bool wifiEnabled =
        server.arg("wifiEnabled") == "1";

    bool bleEnabled =
        server.arg("bleEnabled") == "1";

    uint32_t wifiInterval =
        (uint32_t)strtoul(wifiValue.c_str(), nullptr, 10);

    uint32_t bleInterval =
        (uint32_t)strtoul(bleValue.c_str(), nullptr, 10);

    if (
        wifiInterval < SCAN_INTERVAL_MIN ||
        wifiInterval > SCAN_INTERVAL_MAX ||
        bleInterval < SCAN_INTERVAL_MIN ||
        bleInterval > SCAN_INTERVAL_MAX
    ) {

        server.send(
            400,
            "application/json",
            "{\"error\":\"Intervalle hors limites\"}"
        );

        return;
    }

    updateScanSettings(
        wifiEnabled,
        wifiInterval,
        bleEnabled,
        bleInterval
    );

    server.send(
        200,
        "application/json; charset=utf-8",
        getScanSettingsJSON()
    );
}

// =========================================================
// NOT FOUND
// =========================================================

static void handleNotFound() {

    server.send(
        404,
        "text/plain",
        "404 - Route inconnue"
    );
}

// =========================================================
// INITIALISATION
// =========================================================

void initWebServer() {

    server.on("/", HTTP_GET, handleRoot);

    server.on("/api/wifi", HTTP_GET, handleWifiApi);
    server.on("/api/ble", HTTP_GET, handleBleApi);

    server.on("/api/wifi/scan", HTTP_POST, handleWifiScan);
    server.on("/api/ble/scan", HTTP_POST, handleBleScan);

    server.on("/api/settings", HTTP_GET, handleGetSettings);
    server.on("/api/settings", HTTP_POST, handleUpdateSettings);

    server.onNotFound(handleNotFound);

    server.begin();

    Serial.printf(
        "[HTTP] Serveur démarré sur le port %u\n",
        WEB_SERVER_PORT
    );
}

// =========================================================
// HTTP LOOP
// =========================================================

void handleWebServerClient() {

    server.handleClient();
}