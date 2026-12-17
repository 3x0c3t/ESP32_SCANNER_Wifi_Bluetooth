#pragma once

#include <Arduino.h>

const char CSS_CONTENT[] PROGMEM = R"CSS(
*{box-sizing:border-box}
body{background:#101827;color:#e5e7eb;font-family:Arial,sans-serif;margin:0;padding:18px}
.container{max-width:1100px;margin:auto}
h1{color:#38bdf8}
h2{color:#7dd3fc;margin-top:8px}
.card{background:#1e293b;border-radius:12px;padding:18px;margin:16px 0;box-shadow:0 3px 12px #0005}
button{background:#0284c7;color:white;border:0;border-radius:7px;padding:12px 18px;cursor:pointer;margin:5px;font-weight:bold}
button:hover{background:#0369a1}
button:disabled{opacity:.5;cursor:wait}
table{width:100%;border-collapse:collapse;font-size:13px}
th,td{padding:11px 8px;border-bottom:1px solid #334155;text-align:left;overflow-wrap:anywhere}
th{color:#38bdf8}
.status{color:#4ade80;font-weight:bold}
.signal{color:#facc15}
.small{color:#94a3b8;font-size:12px}
.badge{background:#334155;padding:5px 9px;border-radius:5px}
.table-wrap{overflow-x:auto}
@media(max-width:600px){body{padding:10px}table{min-width:600px}}
)CSS";
