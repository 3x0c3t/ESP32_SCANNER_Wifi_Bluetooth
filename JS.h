#pragma once

#include <Arduino.h>

const char JS_CONTENT[] PROGMEM = R"JS(
function escapeHTML(value){
  return String(value).replace(/[&<>"']/g,c=>({
    '&':'&amp;','<':'&lt;','>':'&gt;','"':'&quot;',"'":'&#39;'
  })[c]);
}

async function runScan(endpoint,buttonId,statusId,resultsId,renderRows,emptyMessage){
  const button=document.getElementById(buttonId);
  const status=document.getElementById(statusId);
  const results=document.getElementById(resultsId);
  button.disabled=true;
  status.textContent="Scan en cours...";
  try{
    const response=await fetch(endpoint,{cache:"no-store"});
    if(!response.ok) throw new Error("HTTP "+response.status);
    const data=await response.json();
    results.innerHTML=renderRows(data);
    status.textContent=data.count+" résultat(s)";
    if(data.count===0) results.innerHTML=emptyMessage;
  }catch(error){
    status.textContent="Erreur : "+error.message;
  }finally{
    button.disabled=false;
  }
}

function scanWifi(){
  runScan("/api/wifi","wifiBtn","wifiStatus","wifiResults",data=>
    data.networks.map(n=>`<tr>
      <td>${escapeHTML(n.ssid||"(Masqué)")}</td>
      <td>${escapeHTML(n.bssid)}</td>
      <td class="signal">${n.rssi} dBm</td>
      <td>${n.channel}</td>
      <td><span class="badge">${escapeHTML(n.security)}</span></td>
    </tr>`).join(""),
    "<tr><td colspan='5'>Aucun réseau détecté</td></tr>");
}

function scanBle(){
  runScan("/api/ble","bleBtn","bleStatus","bleResults",data=>
    data.devices.map(d=>`<tr>
      <td>${escapeHTML(d.name||"Inconnu")}</td>
      <td>${escapeHTML(d.mac)}</td>
      <td class="signal">${d.rssi} dBm</td>
    </tr>`).join(""),
    "<tr><td colspan='3'>Aucun appareil BLE détecté</td></tr>");
}
)JS";
