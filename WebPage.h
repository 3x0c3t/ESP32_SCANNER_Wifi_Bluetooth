#pragma once

#include <Arduino.h>
#include <WiFi.h>

#include "HTML.h"
#include "CSS.h"
#include "JS.h"

// =========================================================
// CONSTRUCTION DE LA PAGE WEB
// =========================================================

inline String buildWebPage() {

    String page;

    // =====================================================
    // RÉCUPÉRATION DES INFORMATIONS WIFI
    // =====================================================

    String wifiSSID;
    String wifiIP;

    if (WiFi.status() == WL_CONNECTED) {

        wifiSSID = WiFi.SSID();
        wifiIP = WiFi.localIP().toString();

    } else {

        wifiSSID = "Non connecté";
        wifiIP = "Non disponible";

    }

    // Valeurs de sécurité
    if (wifiSSID.length() == 0) {
        wifiSSID = "Non disponible";
    }

    if (wifiIP == "0.0.0.0") {
        wifiIP = "Non disponible";
    }

    // =====================================================
    // RÉSERVATION MÉMOIRE
    // =====================================================

    page.reserve(
        strlen(HTML_CONTENT) +
        strlen(CSS_CONTENT) +
        strlen(JS_CONTENT) + 256
    );

    // =====================================================
    // HTML
    // =====================================================

    page += HTML_CONTENT;

    // =====================================================
    // INJECTION DES INFORMATIONS WIFI
    // =====================================================

    page.replace("{{AP_SSID}}", wifiSSID);
    page.replace("{{AP_IP}}", wifiIP);

    // =====================================================
    // CSS
    // =====================================================

    page.replace(
        "</head>",
        String("<style>") +
        CSS_CONTENT +
        "</style></head>"
    );

    // =====================================================
    // JAVASCRIPT
    // =====================================================

    page.replace(
        "</body>",
        String("<script>") +
        JS_CONTENT +
        "</script></body>"
    );

    // =====================================================
    // RETOUR PAGE COMPLETE
    // =====================================================

    return page;
}