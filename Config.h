#pragma once

// =========================================================
// WIFI STATION CONFIGURATION
// =========================================================

// NOM sur le réseau
#define DEVICE_HOSTNAME "ESP32-SCANNER"
#define BLE_DEVICE_NAME "ESP32_SCANNER"


// WIFI NETWORK 1
#define WIFI_SSID_1 "🏴‍☠️N0wifiHere👽"
#define WIFI_PASSWORD_1 "@PassWeurd"

// WIFI NETWORK 2
#define WIFI_SSID_2 "MyBOX"
#define WIFI_PASSWORD_2 "InsertPWD"

// Délai de connexion initiale
#define WIFI_CONNECT_TIMEOUT_MS 10000

// Tentative de reconnexion
#define WIFI_RECONNECT_INTERVAL_MS 5000

// Serveur HTTP
#define WEB_SERVER_PORT 80

// Port série
#define SERIAL_BAUD_RATE 115200

// Durées des scans
#define BLE_SCAN_SECONDS 4
