/*
 * =========================================================
 * ESP32 WIFI + BLUETOOTH SCANNER
 * =========================================================
 *
 * WIFI :
 *   - Réseau 1 prioritaire
 *   - Réseau 2 secondaire
 *   - Timeout de 5 secondes par réseau
 *   - Nouvelle tentative toutes les 5 secondes
 *   - Reconnexion automatique
 *
 * SERVICES :
 *   - Serveur HTTP
 *   - Scanner BLE
 *   - mDNS
 *
 * =========================================================
 */

#include <WiFi.h>
#include <ESPmDNS.h>

#include "Config.h"
#include "BleScanner.h"
#include "ScanManager.h"
#include "WebServerManager.h"

// =========================================================
// GLOBAL VARIABLES
// =========================================================

bool mdnsStarted = false;

unsigned long lastReconnectAttempt = 0;

// =========================================================
// mDNS STOP
// =========================================================

void stopMDNS() {

    if (mdnsStarted) {

        Serial.println("[mDNS] Arrêt du service...");

        MDNS.end();

        mdnsStarted = false;
    }
}

// =========================================================
// mDNS START
// =========================================================

void startMDNS() {

    if (mdnsStarted || WiFi.status() != WL_CONNECTED) {
        return;
    }

    Serial.println("[mDNS] Démarrage...");

    if (MDNS.begin(DEVICE_HOSTNAME)) {

        MDNS.addService("http", "tcp", WEB_SERVER_PORT);

        mdnsStarted = true;

        Serial.println("[mDNS] Service actif.");
        Serial.print("[mDNS] Adresse : http://");
        Serial.print(DEVICE_HOSTNAME);
        Serial.println(".local");

    } else {

        Serial.println("[mDNS] Échec du démarrage.");
    }
}

// =========================================================
// CLEAN WIFI DISCONNECTION
// =========================================================

void resetWiFi() {

    stopMDNS();

    WiFi.disconnect(true, false);

    delay(250);

    WiFi.mode(WIFI_STA);

    WiFi.setHostname(DEVICE_HOSTNAME);
}

// =========================================================
// TRY ONE WIFI NETWORK
// =========================================================

bool tryWiFiNetwork(const char* ssid, const char* password) {

    Serial.println();
    Serial.println("--------------------------------");
    Serial.print("[WiFi] Tentative : ");
    Serial.println(ssid);
    Serial.println("--------------------------------");

    // Nettoyage de la connexion précédente
    resetWiFi();

    WiFi.begin(ssid, password);

    unsigned long startTime = millis();

    while (millis() - startTime < WIFI_CONNECT_TIMEOUT_MS) {

        if (WiFi.status() == WL_CONNECTED) {

            Serial.println();
            Serial.println("[WiFi] Connexion réussie !");
            Serial.print("[WiFi] Réseau : ");
            Serial.println(WiFi.SSID());

            Serial.print("[WiFi] Adresse IP : ");
            Serial.println(WiFi.localIP());

            Serial.print("[WiFi] Signal RSSI : ");
            Serial.print(WiFi.RSSI());
            Serial.println(" dBm");

            return true;
        }

        Serial.print(".");

        delay(250);
    }

    Serial.println();

    Serial.print("[WiFi] Échec de connexion à ");
    Serial.println(ssid);

    resetWiFi();

    return false;
}

// =========================================================
// WIFI CONNECTION CYCLE
// =========================================================

bool connectWiFi() {

    // Réseau 1 : priorité
    if (tryWiFiNetwork(WIFI_SSID_1, WIFI_PASSWORD_1)) {

        startMDNS();

        return true;
    }

    // Réseau 2 : secondaire
    if (tryWiFiNetwork(WIFI_SSID_2, WIFI_PASSWORD_2)) {

        startMDNS();

        return true;
    }

    Serial.println();
    Serial.println("[WiFi] Aucun réseau disponible.");
    Serial.println("[WiFi] Nouvelle tentative dans 5 secondes.");

    lastReconnectAttempt = millis();

    return false;
}

// =========================================================
// SETUP
// =========================================================

void setup() {

    Serial.begin(SERIAL_BAUD_RATE);

    delay(1000);

    Serial.println();
    Serial.println("================================");
    Serial.println(" ESP32 WIFI + BLE SCANNER");
    Serial.println("================================");

    // -----------------------------------------------------
    // WIFI
    // -----------------------------------------------------

    WiFi.persistent(false);

    WiFi.setAutoReconnect(false);

    WiFi.mode(WIFI_STA);

    WiFi.setHostname(DEVICE_HOSTNAME);

    connectWiFi();

    // -----------------------------------------------------
    // BLUETOOTH BLE
    // -----------------------------------------------------

    Serial.println();
    Serial.println("[BLE] Initialisation...");

    initBleScanner();

    // -----------------------------------------------------
    // HTTP SERVER
    // -----------------------------------------------------

    Serial.println();
    Serial.println("[HTTP] Initialisation...");

    initWebServer();

    Serial.println();
    Serial.println("================================");
    Serial.println("[SYSTEM] Initialisation terminée");
    Serial.println("================================");
}

// =========================================================
// LOOP
// =========================================================

void loop() {

    // -----------------------------------------------------
    // WIFI CONNECTED
    // -----------------------------------------------------

    if (WiFi.status() == WL_CONNECTED) {

        // Redémarrage mDNS si nécessaire
        if (!mdnsStarted) {
            startMDNS();
        }
    }

    // -----------------------------------------------------
    // WIFI DISCONNECTED
    // -----------------------------------------------------

    else {

        // Arrêt mDNS
        if (mdnsStarted) {
            stopMDNS();
        }

        // Nouvelle tentative toutes les 5 secondes
        if (millis() - lastReconnectAttempt >= WIFI_RECONNECT_INTERVAL_MS) {

            Serial.println();
            Serial.println("[WiFi] Reconnexion automatique...");

            lastReconnectAttempt = millis();

            connectWiFi();
        }
    }

    // -----------------------------------------------------
    // HTTP SERVER
    // -----------------------------------------------------

    handleWebServerClient();

    // -----------------------------------------------------
    // LOOP DELAY
    // -----------------------------------------------------

    delay(10);
}