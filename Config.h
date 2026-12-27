#pragma once

// =========================================================
// WIFI STATION CONFIGURATION
// =========================================================

// NOM sur le réseau
#define DEVICE_HOSTNAME "ESP32-SCANNER"
#define BLE_DEVICE_NAME "ESP32_SCANNER"


// =========================================================
// UNCOMMENT TO USE
// WIFI NETWORK 1
//#define WIFI_SSID_1 "🏴‍☠️N0wifiHere👽"
//#define WIFI_PASSWORD_1 "@PassWeurd"

// WIFI NETWORK 2
//#define WIFI_SSID_2 "MyBOX"
//#define WIFI_PASSWORD_2 "InsertPWD"
// =========================================================




// =========================================================
// WIFI CONNECTION
// =========================================================

// Délai de connexion initiale (millisecondes)
#define WIFI_CONNECT_TIMEOUT_MS 10000

// Tentative de reconnexion (millisecondes)
#define WIFI_RECONNECT_INTERVAL_MS 5000


// =========================================================
// HTTP SERVER
// =========================================================

// Port du serveur HTTP
#define WEB_SERVER_PORT 80


// =========================================================
// SERIAL
// =========================================================

// Port série
#define SERIAL_BAUD_RATE 115200


// =========================================================
// WIFI SCAN CONFIGURATION
// =========================================================

// Intervalle Wi-Fi par défaut (secondes)
#define WIFI_SCAN_INTERVAL_DEFAULT 10


// =========================================================
// BLUETOOTH BLE SCAN CONFIGURATION
// =========================================================

// Intervalle BLE par défaut (secondes)
#define BLE_SCAN_INTERVAL_DEFAULT 10

// Durée effective d'un scan BLE (secondes)
#define BLE_SCAN_SECONDS 4


// =========================================================
// SCAN INTERVAL LIMITS
// =========================================================

// Intervalle minimum autorisé (secondes)
#define SCAN_INTERVAL_MIN 5

// Intervalle maximum autorisé (secondes)
#define SCAN_INTERVAL_MAX 3600