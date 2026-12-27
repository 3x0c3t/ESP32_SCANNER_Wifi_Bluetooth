#pragma once

#include <Arduino.h>

const char JS_CONTENT[] PROGMEM = R"JS(

// =====================================================
// UTILITAIRES
// =====================================================

function escapeHTML(value) {

    return String(value).replace(/[&<>"']/g, c => ({
        '&': '&amp;',
        '<': '&lt;',
        '>': '&gt;',
        '"': '&quot;',
        "'": '&#39;'
    })[c]);
}

// =====================================================
// CHARGEMENT DES PARAMETRES
// =====================================================

async function loadSettings() {

    try {

        const response = await fetch(
            "/api/settings",
            {cache: "no-store"}
        );

        if (!response.ok) {
            throw new Error("HTTP " + response.status);
        }

        const data = await response.json();

        document.getElementById("wifiEnabled").checked =
            data.wifiEnabled;

        document.getElementById("bleEnabled").checked =
            data.bleEnabled;

        document.getElementById("wifiInterval").value =
            data.wifiInterval;

        document.getElementById("bleInterval").value =
            data.bleInterval;

        document.getElementById("settingsStatus").textContent =
            "Paramètres chargés.";

    }

    catch(error) {

        document.getElementById("settingsStatus").textContent =
            "Erreur : " + error.message;

    }
}

// =====================================================
// SAUVEGARDE DES PARAMETRES
// =====================================================

async function saveSettings() {

    const button =
        document.getElementById("saveSettingsBtn");

    const status =
        document.getElementById("settingsStatus");

    const wifiInterval =
        Number(document.getElementById("wifiInterval").value);

    const bleInterval =
        Number(document.getElementById("bleInterval").value);

    if (
        !Number.isInteger(wifiInterval) ||
        !Number.isInteger(bleInterval) ||
        wifiInterval < 5 ||
        wifiInterval > 3600 ||
        bleInterval < 5 ||
        bleInterval > 3600
    ) {

        status.textContent =
            "Intervalle invalide : choisir entre 5 et 3600 secondes.";

        return;
    }

    const params = new URLSearchParams({

        wifiEnabled:
            document.getElementById("wifiEnabled").checked ? "1" : "0",

        wifiInterval: wifiInterval,

        bleEnabled:
            document.getElementById("bleEnabled").checked ? "1" : "0",

        bleInterval: bleInterval

    });

    button.disabled = true;

    status.textContent = "Enregistrement...";

    try {

        const response = await fetch(
            "/api/settings",
            {
                method: "POST",

                headers: {
                    "Content-Type":
                        "application/x-www-form-urlencoded"
                },

                body: params.toString()
            }
        );

        if (!response.ok) {
            throw new Error("HTTP " + response.status);
        }

        const data = await response.json();

        status.textContent =
            "Configuration enregistrée dans l'ESP32.";

        console.log("Paramètres :", data);

    }

    catch(error) {

        status.textContent =
            "Erreur : " + error.message;

    }

    finally {

        button.disabled = false;

    }
}

// =====================================================
// SCAN MANUEL
// =====================================================

async function runScan(
    endpoint,
    buttonId,
    statusId,
    resultsId,
    renderRows,
    emptyMessage
) {

    const button = document.getElementById(buttonId);

    const status = document.getElementById(statusId);

    const results = document.getElementById(resultsId);

    button.disabled = true;

    status.textContent = "Scan en cours...";

    try {

        const response = await fetch(
            endpoint,
            {
                method: "POST",
                cache: "no-store"
            }
        );

        if (!response.ok) {
            throw new Error("HTTP " + response.status);
        }

        const data = await response.json();

        results.innerHTML = renderRows(data);

        status.textContent =
            data.count + " résultat(s)";

        if (data.count === 0) {
            results.innerHTML = emptyMessage;
        }

    }

    catch(error) {

        status.textContent =
            "Erreur : " + error.message;

    }

    finally {

        button.disabled = false;

    }
}

// =====================================================
// WIFI
// =====================================================

function renderWifi(data) {

    return data.networks.map(n => `

        <tr>

            <td>${escapeHTML(n.ssid || "(Masqué)")}</td>

            <td>${escapeHTML(n.bssid)}</td>

            <td class="signal">${n.rssi} dBm</td>

            <td>${n.channel}</td>

            <td>
                <span class="badge">
                    ${escapeHTML(n.security)}
                </span>
            </td>

        </tr>

    `).join("");
}

function scanWifi() {

    runScan(
        "/api/wifi/scan",
        "wifiBtn",
        "wifiStatus",
        "wifiResults",
        renderWifi,
        "<tr><td colspan='5'>Aucun réseau détecté</td></tr>"
    );

}

// =====================================================
// BLUETOOTH BLE
// =====================================================

function renderBle(data) {

    return data.devices.map(d => `

        <tr>

            <td>${escapeHTML(d.name || "Inconnu")}</td>

            <td>${escapeHTML(d.mac)}</td>

            <td class="signal">${d.rssi} dBm</td>

        </tr>

    `).join("");
}

function scanBle() {

    runScan(
        "/api/ble/scan",
        "bleBtn",
        "bleStatus",
        "bleResults",
        renderBle,
        "<tr><td colspan='3'>Aucun appareil BLE détecté</td></tr>"
    );

}

// =====================================================
// ACTUALISATION DES RESULTATS
// =====================================================

async function refreshResults() {

    try {

        // WIFI
        const wifiResponse = await fetch(
            "/api/wifi",
            {cache: "no-store"}
        );

        if (wifiResponse.ok) {

            const wifi = await wifiResponse.json();

            document.getElementById("wifiResults").innerHTML =
                wifi.count > 0
                    ? renderWifi(wifi)
                    : "<tr><td colspan='5'>Aucun réseau détecté</td></tr>";

            document.getElementById("wifiStatus").textContent =
                wifi.count + " résultat(s)";

        }

        // BLE
        const bleResponse = await fetch(
            "/api/ble",
            {cache: "no-store"}
        );

        if (bleResponse.ok) {

            const ble = await bleResponse.json();

            document.getElementById("bleResults").innerHTML =
                ble.count > 0
                    ? renderBle(ble)
                    : "<tr><td colspan='3'>Aucun appareil BLE détecté</td></tr>";

            document.getElementById("bleStatus").textContent =
                ble.count + " résultat(s)";

        }

    }

    catch(error) {

        console.error("Actualisation :", error);

    }
}

// =====================================================
// INITIALISATION
// =====================================================

document.addEventListener("DOMContentLoaded", () => {

    loadSettings();

    refreshResults();

    // Actualisation des résultats toutes les 2 secondes
    setInterval(refreshResults, 2000);

});

)JS";