#pragma once
#include <Arduino.h>

const char CSS_CONTENT[] PROGMEM = R"CSS(

* {
    box-sizing: border-box;
}

body {
    background: #101827;
    color: #e5e7eb;
    font-family: Arial, sans-serif;
    margin: 0;
    padding: 18px;
}

.container {
    width: 100%;
    max-width: 1600px;
    margin: auto;
}

h1 {
    color: #38bdf8;
    text-align: center;
    margin-bottom: 24px;
}

h2 {
    color: #7dd3fc;
    margin-top: 8px;
    font-size: 19px;
}

.card {
    background: #1e293b;
    border-radius: 12px;
    padding: 18px;
    margin: 16px 0;
    box-shadow: 0 3px 12px #0005;
}

/* BOUTONS */

button {
    background: #0284c7;
    color: white;
    border: 0;
    border-radius: 7px;
    padding: 12px 18px;
    cursor: pointer;
    margin: 5px;
    font-weight: bold;
}

button:hover {
    background: #0369a1;
}

button:disabled {
    opacity: .5;
    cursor: wait;
}

/* GRILLE DES DEUX SCANNERS */

.scanner-grid {
    display: grid;
    grid-template-columns: repeat(2, minmax(0, 1fr));
    gap: 18px;
    align-items: start;
}

.scanner-panel {
    min-width: 0;
    margin: 0;
    overflow: hidden;
}

/* TABLEAUX */

.table-wrap {
    width: 100%;
    overflow-x: auto;
}

table {
    width: 100%;
    border-collapse: collapse;
    font-size: 13px;
}

th,
td {
    padding: 11px 8px;
    border-bottom: 1px solid #334155;
    text-align: left;
    overflow-wrap: anywhere;
}

th {
    color: #38bdf8;
    white-space: nowrap;
}

.signal {
    color: #facc15;
}

/* STATUTS */

.status {
    color: #4ade80;
    font-weight: bold;
}

.small {
    color: #94a3b8;
    font-size: 12px;
}

.badge {
    background: #334155;
    padding: 5px 9px;
    border-radius: 5px;
}

.footer {
    text-align: center;
    margin-top: 25px;
}

/* TABLETTE ET MOBILE */

@media (max-width: 850px) {

    body {
        padding: 10px;
    }

    .scanner-grid {
        grid-template-columns: 1fr;
    }

    .scanner-panel {
        width: 100%;
    }

    table {
        min-width: 520px;
    }

    h1 {
        font-size: 22px;
    }
}

)CSS";
