#include "ScanManager.h"

#include <Preferences.h>

#include "Config.h"
#include "ScanManager.h"
#include "WifiScanner.h"
#include "BleScanner.h"

// =========================================================
// VARIABLES
// =========================================================

static Preferences preferences;

static ScanSettings settings;

static String wifiResults =
    "{\"count\":0,\"networks\":[]}";

static String bleResults =
    "{\"count\":0,\"devices\":[]}";

static unsigned long lastWifiScan = 0;
static unsigned long lastBleScan = 0;

static bool firstWifiScan = true;
static bool firstBleScan = true;

// =========================================================
// VALIDATION
// =========================================================

static uint32_t validateInterval(uint32_t value) {

    if (value < SCAN_INTERVAL_MIN) {
        return SCAN_INTERVAL_MIN;
    }

    if (value > SCAN_INTERVAL_MAX) {
        return SCAN_INTERVAL_MAX;
    }

    return value;
}

// =========================================================
// INITIALISATION
// =========================================================

void initScanManager() {

    Serial.println();
    Serial.println("[SCAN] Initialisation du gestionnaire...");

    preferences.begin("scanner", false);

    settings.wifiEnabled =
        preferences.getBool("wifiOn", true);

    settings.bleEnabled =
        preferences.getBool("bleOn", true);

    settings.wifiInterval =
        validateInterval(
            preferences.getUInt(
                "wifiInt",
                WIFI_SCAN_INTERVAL_DEFAULT
            )
        );

    settings.bleInterval =
        validateInterval(
            preferences.getUInt(
                "bleInt",
                BLE_SCAN_INTERVAL_DEFAULT
            )
        );

    lastWifiScan = millis();
    lastBleScan = millis();

    Serial.println("[SCAN] Paramètres chargés.");

    Serial.printf(
        "[SCAN] WIFI : %s / %lu secondes\n",
        settings.wifiEnabled ? "ON" : "OFF",
        (unsigned long)settings.wifiInterval
    );

    Serial.printf(
        "[SCAN] BLE : %s / %lu secondes\n",
        settings.bleEnabled ? "ON" : "OFF",
        (unsigned long)settings.bleInterval
    );
}

// =========================================================
// WIFI SCAN
// =========================================================

void runWifiScanNow() {

    Serial.println();
    Serial.println("[SCAN] Lancement du scan Wi-Fi.");

    wifiResults = scanWifiNetworks();

    lastWifiScan = millis();
    firstWifiScan = false;
}

// =========================================================
// BLE SCAN
// =========================================================

void runBleScanNow() {

    Serial.println();
    Serial.println("[SCAN] Lancement du scan BLE.");

    bleResults = scanBleDevices();

    lastBleScan = millis();
    firstBleScan = false;
}

// =========================================================
// AUTOMATIC SCANNING
// =========================================================

void loopScanManager() {

    unsigned long now = millis();

    // -----------------------------------------------------
    // WIFI
    // -----------------------------------------------------

    if (settings.wifiEnabled) {

        unsigned long interval =
            settings.wifiInterval * 1000UL;

        if (
            firstWifiScan ||
            now - lastWifiScan >= interval
        ) {

            runWifiScanNow();
        }
    }

    // -----------------------------------------------------
    // BLUETOOTH BLE
    // -----------------------------------------------------

    now = millis();

    if (settings.bleEnabled) {

        unsigned long interval =
            settings.bleInterval * 1000UL;

        if (
            firstBleScan ||
            now - lastBleScan >= interval
        ) {

            runBleScanNow();
        }
    }
}

// =========================================================
// RESULTS
// =========================================================

String getWifiScanResults() {

    return wifiResults;
}

String getBleScanResults() {

    return bleResults;
}

// =========================================================
// SETTINGS JSON
// =========================================================

String getScanSettingsJSON() {

    String json = "{";

    json += "\"wifiEnabled\":";
    json += settings.wifiEnabled ? "true" : "false";

    json += ",\"wifiInterval\":";
    json += String(settings.wifiInterval);

    json += ",\"bleEnabled\":";
    json += settings.bleEnabled ? "true" : "false";

    json += ",\"bleInterval\":";
    json += String(settings.bleInterval);

    json += "}";

    return json;
}

// =========================================================
// UPDATE SETTINGS
// =========================================================

void updateScanSettings(
    bool wifiEnabled,
    uint32_t wifiInterval,
    bool bleEnabled,
    uint32_t bleInterval
) {

    settings.wifiEnabled = wifiEnabled;
    settings.bleEnabled = bleEnabled;

    settings.wifiInterval =
        validateInterval(wifiInterval);

    settings.bleInterval =
        validateInterval(bleInterval);

    // Sauvegarde permanente
    preferences.putBool(
        "wifiOn",
        settings.wifiEnabled
    );

    preferences.putBool(
        "bleOn",
        settings.bleEnabled
    );

    preferences.putUInt(
        "wifiInt",
        settings.wifiInterval
    );

    preferences.putUInt(
        "bleInt",
        settings.bleInterval
    );

    // Repartir sur un nouvel intervalle
    lastWifiScan = millis();
    lastBleScan = millis();

    firstWifiScan = false;
    firstBleScan = false;

    Serial.println();
    Serial.println("[SCAN] Configuration mise à jour.");

    Serial.println(getScanSettingsJSON());
}