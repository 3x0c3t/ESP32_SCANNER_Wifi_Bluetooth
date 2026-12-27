#pragma once
#include <Arduino.h>

const char HTML_CONTENT[] PROGMEM = R"HTML(

<!DOCTYPE html>
<html lang="fr">

<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>ESP32 Network Scanner</title>
</head>

<body>

<div class="container">

    <h1>ESP32 NETWORK SCANNER</h1>

    <div class="card">

        <p class="status">● Scanner opérationnel</p>

        <p>Réseau Wi-Fi : <strong id="networkName">Chargement...</strong></p>
        <p>Adresse IP ESP32 : <strong id="espIp">Chargement...</strong></p>

        <button id="wifiBtn" onclick="scanWifi()">SCAN WIFI</button>
        <button id="bleBtn" onclick="scanBle()">SCAN BLUETOOTH BLE</button>

    </div>

    <div class="scanner-grid">

        <!-- SCANNER WIFI -->
        <section class="card scanner-panel">

            <h2>📡 Réseaux Wi-Fi</h2>

            <p id="wifiStatus" class="small">En attente du scan...</p>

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

        <!-- SCANNER BLUETOOTH -->
        <section class="card scanner-panel">

            <h2>🔵 Appareils Bluetooth BLE</h2>

            <p id="bleStatus" class="small">En attente du scan...</p>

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

    <p class="small footer">
        ESP32 Scanner | Wi-Fi 2.4 GHz | Bluetooth Low Energy
    </p>

</div>

</body>
</html>

)HTML";
