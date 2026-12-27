#pragma once

#include <Arduino.h>

const char HTML_CONTENT[] PROGMEM = R"HTML(

<!DOCTYPE html>
<html lang="fr">

<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1">
    <title>ESP32 Network Scanner</title>
</head>

<body>

<div class="container">

    <!-- =================================================
         EN-TETE
         ================================================= -->

    <header class="page-header">
        <h1>-3xØc3t- ESP32 NETWORK SCANNER</h1>
    </header>


    <!-- =================================================
         ETAT DE L'ESP32
         ================================================= -->

    <section class="card connection-panel">

        <div class="connection-status">
            <span class="status-indicator">●</span>
            <strong>Scanner opérationnel</strong>
        </div>

        <div class="connection-info">

            <div>
                <span class="info-label">Point d'accès</span>
                <strong id="networkName">{{AP_SSID}}</strong>
            </div>

            <div>
                <span class="info-label">Adresse IP</span>
                <strong id="espIp">{{AP_IP}}</strong>
            </div>

        </div>

    </section>


    <!-- =================================================
         CONFIGURATION DES SCANNERS
         ================================================= -->

    <section class="card settings-panel">

        <div class="section-heading">
            <h2>⚙️ Configuration des scanners</h2>
            <span class="small">Paramètres enregistrés dans l'ESP32</span>
        </div>


        <div class="settings-grid">

            <!-- CONFIGURATION WIFI -->

            <div class="setting-box">

                <h3>📡 Scanner Wi-Fi</h3>

                <div class="setting-controls">

                    <label class="switch-label">
                        <input
                            type="checkbox"
                            id="wifiEnabled"
                        >
                        <span>Activer</span>
                    </label>

                    <label class="interval-label" for="wifiInterval">
                        Intervalle
                    </label>

                    <input
                        type="number"
                        id="wifiInterval"
                        min="5"
                        max="3600"
                        step="1"
                        value="10"
                    >

                    <span class="unit">secondes</span>

                </div>

            </div>


            <!-- CONFIGURATION BLE -->

            <div class="setting-box">

                <h3>🔵 Scanner Bluetooth BLE</h3>

                <div class="setting-controls">

                    <label class="switch-label">
                        <input
                            type="checkbox"
                            id="bleEnabled"
                        >
                        <span>Activer</span>
                    </label>

                    <label class="interval-label" for="bleInterval">
                        Intervalle
                    </label>

                    <input
                        type="number"
                        id="bleInterval"
                        min="5"
                        max="3600"
                        step="1"
                        value="10"
                    >

                    <span class="unit">secondes</span>

                </div>

                <p class="setting-note">
                    Durée d'un scan BLE : 4 secondes.
                </p>

            </div>

        </div>


        <!-- SAUVEGARDE -->

        <div class="settings-actions">

            <button id="saveSettingsBtn" onclick="saveSettings()">
                ENREGISTRER LA CONFIGURATION
            </button>

            <p id="settingsStatus" class="settings-status">
                Configuration chargée depuis l'ESP32.
            </p>

        </div>

    </section>


    <!-- =================================================
         SCANNERS WIFI ET BLUETOOTH
         ================================================= -->

    <div class="scanner-grid">


        <!-- =============================================
             SCANNER WIFI
             ============================================= -->

        <section class="card scanner-panel">

            <div class="scanner-header">

                <h2>📡 Scanner Wi-Fi</h2>

                <button
                    id="wifiBtn"
                    class="scan-button"
                    onclick="scanWifi()"
                >
                    SCAN WIFI
                </button>

            </div>

            <p id="wifiStatus" class="scanner-status">
                En attente du scan...
            </p>

            <div class="table-wrap">

                <table>

                    <thead>
                        <tr>
                            <th>SSID</th>
                            <th>BSSID</th>
                            <th>RSSI</th>
                            <th>Canal</th>
                            <th>Sécurité</th>
                        </tr>
                    </thead>

                    <tbody id="wifiResults"></tbody>

                </table>

            </div>

        </section>


        <!-- =============================================
             SCANNER BLUETOOTH BLE
             ============================================= -->

        <section class="card scanner-panel">

            <div class="scanner-header">

                <h2>🔵 Scanner Bluetooth BLE</h2>

                <button
                    id="bleBtn"
                    class="scan-button"
                    onclick="scanBle()"
                >
                    SCAN BLUETOOTH BLE
                </button>

            </div>

            <p id="bleStatus" class="scanner-status">
                En attente du scan...
            </p>

            <div class="table-wrap">

                <table>

                    <thead>
                        <tr>
                            <th>Nom</th>
                            <th>Adresse MAC</th>
                            <th>RSSI</th>
                        </tr>
                    </thead>

                    <tbody id="bleResults"></tbody>

                </table>

            </div>

        </section>

    </div>


    <!-- =================================================
         PIED DE PAGE
         ================================================= -->

    <footer class="footer">
        ESP32 Scanner | Wi-Fi 2.4 GHz | Bluetooth Low Energy
    </footer>

</div>

</body>
</html>

)HTML";