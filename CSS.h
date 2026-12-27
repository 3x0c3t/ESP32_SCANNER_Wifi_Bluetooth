#pragma once

#include <Arduino.h>

const char CSS_CONTENT[] PROGMEM = R"CSS(

/* =========================================================
   1. BASE GENERALE
   ========================================================= */

* {
    box-sizing: border-box;
}

body {
    background: #101827;
    color: #e5e7eb;
    font-family: Arial, sans-serif;
    margin: 0;
    padding: 12px;
}

.container {
    width: 100%;
    max-width: 1600px;
    margin: 0 auto;
}


/* =========================================================
   2. TITRES
   ========================================================= */

.page-header {
    text-align: center;
    margin-bottom: 14px;
}

h1 {
    color: #38bdf8;
    font-size: 25px;
    margin: 8px 0 14px;
}

h2 {
    color: #7dd3fc;
    font-size: 18px;
    margin: 0;
}

h3 {
    color: #38bdf8;
    font-size: 15px;
    margin: 0;
}


/* =========================================================
   3. CARTES GENERALES
   ========================================================= */

.card {
    background: #1e293b;
    border-radius: 10px;
    padding: 13px;
    margin: 12px 0;
    box-shadow: 0 3px 10px #0004;
}


/* =========================================================
   4. BOUTONS
   ========================================================= */

button {
    background: #0284c7;
    color: white;
    border: none;
    border-radius: 6px;
    padding: 9px 14px;
    cursor: pointer;
    font-size: 12px;
    font-weight: bold;
    white-space: nowrap;
    transition: background 0.2s;
}

button:hover {
    background: #0369a1;
}

button:disabled {
    opacity: 0.5;
    cursor: wait;
}


/* =========================================================
   5. CONNEXION ET INFORMATIONS ESP32
   ========================================================= */

.connection-panel {
    padding: 10px 15px;
}

.connection-status {
    display: flex;
    align-items: center;
    gap: 8px;
    color: #4ade80;
    font-size: 14px;
    margin-bottom: 10px;
}

.status-indicator {
    color: #4ade80;
    font-size: 16px;
}

.connection-info {
    display: flex;
    flex-wrap: wrap;
    gap: 12px 35px;
    align-items: center;
}

.connection-info > div {
    display: flex;
    align-items: center;
    gap: 8px;
    font-size: 13px;
}

.info-label {
    color: #94a3b8;
}


/* =========================================================
   6. CONFIGURATION DES SCANNERS
   ========================================================= */

.settings-panel {
    padding: 13px;
}

.section-heading {
    display: flex;
    justify-content: space-between;
    align-items: center;
    flex-wrap: wrap;
    gap: 6px;
    margin-bottom: 12px;
}

.small {
    color: #94a3b8;
    font-size: 11px;
}


/* Grille des deux configurations */

.settings-grid {
    display: grid;
    grid-template-columns: repeat(2, minmax(0, 1fr));
    gap: 12px;
}


/* Bloc Wi-Fi ou BLE */

.setting-box {
    background: #101827;
    border: 1px solid #334155;
    border-radius: 8px;
    padding: 11px 12px;
    min-width: 0;
}

.setting-box h3 {
    margin-bottom: 12px;
}


/* Tous les contrôles sur une seule ligne */

.setting-controls {
    display: flex;
    align-items: center;
    flex-wrap: nowrap;
    gap: 9px;
    min-width: 0;
}


/* Case à cocher */

.switch-label {
    display: flex;
    align-items: center;
    gap: 6px;
    cursor: pointer;
    white-space: nowrap;
    font-size: 12px;
    margin: 0;
}

.switch-label input {
    width: 16px;
    height: 16px;
    margin: 0;
    accent-color: #0284c7;
    cursor: pointer;
}


/* Libellé intervalle */

.interval-label {
    color: #cbd5e1;
    font-size: 12px;
    white-space: nowrap;
    margin-left: auto;
}


/* Champ numérique compact */

.setting-box input[type="number"] {
    width: 65px;
    min-width: 55px;
    padding: 7px 5px;
    background: #1e293b;
    color: white;
    border: 1px solid #475569;
    border-radius: 5px;
    font-size: 13px;
    text-align: center;
}


/* Unité */

.unit {
    color: #94a3b8;
    font-size: 11px;
    white-space: nowrap;
}


/* Note durée BLE */

.setting-note {
    color: #94a3b8;
    font-size: 11px;
    margin: 9px 0 0;
}


/* Sauvegarde */

.settings-actions {
    display: flex;
    align-items: center;
    flex-wrap: wrap;
    gap: 10px;
    margin-top: 12px;
}

#saveSettingsBtn {
    background: #15803d;
}

#saveSettingsBtn:hover {
    background: #166534;
}

#saveSettingsBtn:disabled {
    opacity: 0.5;
    cursor: wait;
}

.settings-status {
    color: #4ade80;
    font-size: 12px;
    margin: 0;
    min-height: 16px;
}


/* =========================================================
   7. ORGANISATION DES SCANNERS
   ========================================================= */

.scanner-grid {
    display: grid;
    grid-template-columns: repeat(2, minmax(0, 1fr));
    gap: 14px;
    align-items: start;
}

.scanner-panel {
    min-width: 0;
    margin: 0;
    overflow: hidden;
    padding: 13px;
}


/* En-tête du scanner : titre + bouton */

.scanner-header {
    display: flex;
    justify-content: space-between;
    align-items: center;
    flex-wrap: wrap;
    gap: 8px;
    margin-bottom: 9px;
}

.scan-button {
    flex-shrink: 0;
}


/* Etat du scanner */

.scanner-status {
    color: #94a3b8;
    font-size: 11px;
    margin: 5px 0 10px;
    min-height: 14px;
}


/* =========================================================
   8. TABLEAUX DE RESULTATS
   ========================================================= */

.table-wrap {
    width: 100%;
    overflow-x: auto;
}

table {
    width: 100%;
    border-collapse: collapse;
    font-size: 12px;
}

th,
td {
    padding: 8px 7px;
    border-bottom: 1px solid #334155;
    text-align: left;
    overflow-wrap: anywhere;
}

th {
    color: #38bdf8;
    white-space: nowrap;
    font-weight: bold;
}

td {
    color: #e5e7eb;
}

.signal {
    color: #facc15;
}


/* =========================================================
   9. PIED DE PAGE
   ========================================================= */

.footer {
    text-align: center;
    color: #64748b;
    font-size: 11px;
    margin: 18px 0 8px;
}


/* =========================================================
   10. TABLETTES
   ========================================================= */

@media (max-width: 950px) {

    .settings-grid {
        grid-template-columns: 1fr;
    }

    .scanner-grid {
        grid-template-columns: 1fr;
    }

}


/* =========================================================
   11. MOBILES
   ========================================================= */

@media (max-width: 600px) {

    body {
        padding: 8px;
    }

    h1 {
        font-size: 19px;
    }

    h2 {
        font-size: 16px;
    }

    .card {
        padding: 10px;
        margin: 9px 0;
    }

    .connection-info {
        gap: 8px 18px;
    }

    .connection-info > div {
        font-size: 12px;
    }

    .section-heading {
        align-items: flex-start;
        flex-direction: column;
    }

    .setting-box {
        padding: 10px;
    }

    .setting-controls {
        gap: 6px;
    }

    .interval-label {
        font-size: 11px;
    }

    .setting-box input[type="number"] {
        width: 58px;
        min-width: 48px;
    }

    .switch-label {
        font-size: 11px;
    }

    .unit {
        font-size: 10px;
    }

    .scanner-header {
        gap: 7px;
    }

    .scan-button {
        padding: 8px 10px;
        font-size: 11px;
    }

    table {
        min-width: 480px;
    }

}


/* =========================================================
   FIN DU CSS
   ========================================================= */

)CSS";