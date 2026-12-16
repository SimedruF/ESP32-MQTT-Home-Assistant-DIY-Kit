#ifndef WEBPAGES_H
#define WEBPAGES_H

#include <Arduino.h>

// HTML dashboard – ESP32 MQTT Home Assistant DIY Kit
const char htmlPage[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="ro">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0">
<title>ESP32 HA Kit</title>
<style>
*{margin:0;padding:0;box-sizing:border-box}
body{font-family:'Segoe UI',sans-serif;background:linear-gradient(135deg,#1e293b,#0f172a);min-height:100vh;padding:20px}
.container{max-width:960px;margin:0 auto;background:#fff;border-radius:16px;box-shadow:0 20px 60px rgba(0,0,0,.35);padding:28px}
h1{text-align:center;color:#1e40af;font-size:2em;margin-bottom:4px}
.subtitle{text-align:center;color:#64748b;font-size:.9em;margin-bottom:24px}
.language-control{display:flex;justify-content:flex-end;align-items:center;gap:8px;margin:-12px 0 14px;color:#475569;font-size:.86em;font-weight:700}
.language-control select{padding:6px 9px;border:1px solid #cbd5e1;border-radius:7px;background:#fff;color:#1e293b;font-weight:700}
/* Tabs */
.tabs{display:flex;gap:8px;border-bottom:2px solid #e5e7eb;margin-bottom:24px}
.tab-btn{padding:10px 22px;background:none;border:none;border-bottom:3px solid transparent;font-weight:600;color:#64748b;cursor:pointer;transition:all .25s;font-size:.95em}
.tab-btn.active{color:#1e40af;border-bottom-color:#1e40af}
.tab-btn:hover{color:#1e40af}
.tab{display:none}.tab.active{display:block}
/* MQTT status bar */
.mqtt-bar{padding:10px 16px;border-radius:8px;font-weight:600;font-size:.9em;margin-bottom:20px;text-align:center}
.mqtt-ok{background:#d1fae5;color:#065f46}
.mqtt-err{background:#fee2e2;color:#991b1b}
.mqtt-unknown{background:#fef3c7;color:#92400e}
/* Cards grid */
.cards{display:grid;grid-template-columns:repeat(auto-fit,minmax(200px,1fr));gap:16px;margin-bottom:24px}
.card{border-radius:12px;padding:22px;text-align:center;color:#fff;position:relative;overflow:hidden}
.card-label{font-size:.8em;opacity:.85;margin-bottom:8px;text-transform:uppercase;letter-spacing:.05em}
.card-value{font-size:2.8em;font-weight:700;line-height:1}
.card-unit{font-size:1em;opacity:.8;margin-top:4px}
.card-temp{background:linear-gradient(135deg,#f97316,#ef4444)}
.card-hum{background:linear-gradient(135deg,#3b82f6,#6366f1)}
/* Motion card */
.card-motion{background:linear-gradient(135deg,#10b981,#059669);transition:background .4s}
.card-motion.alert{background:linear-gradient(135deg,#ef4444,#dc2626)}
.motion-circle{width:60px;height:60px;border-radius:50%;margin:8px auto;display:flex;align-items:center;justify-content:center;font-size:1.8em;background:rgba(255,255,255,.2)}
.motion-circle.pulse{animation:pulse 1s infinite}
@keyframes pulse{0%,100%{transform:scale(1);box-shadow:0 0 0 0 rgba(255,255,255,.4)}50%{transform:scale(1.08);box-shadow:0 0 0 10px rgba(255,255,255,0)}}
/* Relay card */
.card-relay{background:linear-gradient(135deg,#8b5cf6,#6d28d9)}
.card-input{background:linear-gradient(135deg,#64748b,#475569);transition:background .3s}
.card-input.active{background:linear-gradient(135deg,#f59e0b,#d97706)}
.card-radar{background:linear-gradient(135deg,#0f766e,#134e4a);transition:background .3s}
.card-radar.active{background:linear-gradient(135deg,#e11d48,#9f1239)}
.card-radar.offline{background:linear-gradient(135deg,#64748b,#334155)}
.card-note{font-size:.8em;opacity:.85;margin-top:6px}
.card-link{margin-top:10px;padding:6px 14px;border:1px solid rgba(255,255,255,.6);border-radius:8px;background:rgba(255,255,255,.12);color:#fff;font-weight:600;cursor:pointer}
.relay-state{font-size:2em;font-weight:700;margin:8px 0}
.relay-btns{display:flex;gap:8px;margin-top:10px;justify-content:center}
.relay-btns button{padding:7px 18px;border:2px solid rgba(255,255,255,.6);background:rgba(255,255,255,.15);color:#fff;border-radius:6px;font-weight:700;cursor:pointer;transition:background .2s}
.relay-btns button:hover{background:rgba(255,255,255,.35)}
/* RGB LED card */
.card-rgb{display:none;background:linear-gradient(135deg,#0f172a,#334155)}
.rgb-preview{width:58px;height:58px;border-radius:50%;margin:8px auto;border:3px solid rgba(255,255,255,.7);background:#000;box-shadow:0 0 18px rgba(255,255,255,.3)}
.rgb-controls{display:grid;grid-template-columns:54px 1fr;gap:8px;align-items:center;margin-top:10px;text-align:left;font-size:.8em}
.rgb-controls input[type=color]{width:54px;height:36px;padding:2px;border:2px solid rgba(255,255,255,.6);border-radius:6px;background:transparent;cursor:pointer}
.rgb-controls input[type=range]{width:100%}
.rgb-blink{margin-top:12px;text-align:left;font-size:.85em}
.rgb-blink input[type=number]{width:100%;margin-top:5px;padding:7px;border-radius:6px;border:1px solid #cbd5e1}
.rgb-blink label{display:block;margin-top:8px}
.rgb-meta{font-size:.78em;opacity:.85;margin-top:7px}
/* Info box */
.info-box{background:#f0f9ff;border-left:4px solid #3b82f6;padding:14px 18px;border-radius:8px;font-size:.88em;color:#1e3a5f;line-height:1.8}
.info-box ul{margin-left:18px}
/* Footer */
.footer{text-align:center;margin-top:20px;color:#94a3b8;font-size:.82em}
/* WiFi */
.wifi-status{padding:12px 16px;border-radius:8px;margin-bottom:18px;font-weight:600}
.wifi-ok{background:#d1fae5;color:#065f46}
.wifi-ap{background:#fef3c7;color:#92400e}
.form-group{margin-bottom:14px}
.form-label{display:block;margin-bottom:5px;font-weight:600;color:#1e293b}
.form-input{width:100%;padding:10px;border:2px solid #e2e8f0;border-radius:8px;font-size:1em}
.form-input:focus{outline:none;border-color:#3b82f6}
.btn-row{display:flex;gap:10px;margin-top:18px}
.btn{padding:11px 22px;border:none;border-radius:8px;font-weight:700;cursor:pointer;font-size:.95em;flex:1}
.btn-primary{background:#3b82f6;color:#fff}
.btn-danger{background:#ef4444;color:#fff}
.btn-secondary{background:#e0f2fe;color:#075985;border:1px solid #7dd3fc}
.msg-box{padding:10px;border-radius:8px;text-align:center;margin-top:12px;display:none;font-weight:600}
/* Board info */
.bi-section{border-radius:12px;padding:18px;color:#fff;margin-bottom:14px}
.bi-title{font-size:1.1em;font-weight:700;margin-bottom:12px}
.bi-grid{display:grid;grid-template-columns:repeat(auto-fit,minmax(160px,1fr));gap:12px}
.bi-item-label{font-size:.8em;opacity:.85}
.bi-item-value{font-size:1.1em;font-weight:700;word-break:break-all}
.bi-chip{background:linear-gradient(135deg,#667eea,#764ba2)}
.bi-mem{background:linear-gradient(135deg,#f093fb,#f5576c)}
.bi-sys{background:linear-gradient(135deg,#4facfe,#00f2fe);color:#0c2340}
.bi-sketch{background:linear-gradient(135deg,#fa709a,#fee140);color:#3b1a00}
.bi-iot{background:linear-gradient(135deg,#0f766e,#0891b2)}
.cap-grid{display:grid;grid-template-columns:repeat(auto-fit,minmax(210px,1fr));gap:12px}
.cap-card{background:rgba(255,255,255,.14);border:1px solid rgba(255,255,255,.24);border-radius:10px;padding:14px}
.cap-head{display:flex;align-items:center;justify-content:space-between;gap:10px;margin-bottom:8px}
.cap-name{font-weight:700;font-size:1.05em}
.cap-status{padding:4px 9px;border-radius:999px;font-size:.76em;font-weight:800}
.cap-yes{background:#d1fae5;color:#065f46}
.cap-no{background:#fee2e2;color:#991b1b}
.cap-detail{font-size:.82em;line-height:1.45;opacity:.92}
.cap-note{margin-top:12px;padding:10px 12px;border-radius:8px;background:rgba(15,23,42,.24);font-size:.82em;line-height:1.5}
.bi-btn{padding:11px 28px;background:#3b82f6;color:#fff;border:none;border-radius:8px;font-weight:700;cursor:pointer;font-size:.95em;display:block;margin:0 auto 20px}
/* Serial log */
.serial-toolbar{display:flex;flex-wrap:wrap;gap:9px;align-items:center;margin-bottom:12px}
.serial-toolbar .btn{flex:0 0 auto;padding:9px 16px}
.serial-check{display:flex;align-items:center;gap:7px;color:#475569;font-size:.9em;font-weight:600}
.serial-status{margin-left:auto;color:#64748b;font-size:.85em}
.serial-terminal{height:430px;overflow:auto;background:#07111f;color:#d1fae5;border:1px solid #334155;border-radius:10px;padding:14px;font:13px/1.5 Consolas,'Courier New',monospace;white-space:pre-wrap;overflow-wrap:anywhere;tab-size:2}
/* SPIFFS files */
.fs-summary{display:grid;grid-template-columns:repeat(3,1fr);gap:10px;margin-bottom:18px}
.fs-stat{padding:13px;border-radius:9px;background:#eff6ff;color:#1e3a8a;text-align:center}
.fs-stat strong{display:block;font-size:1.15em;margin-top:3px}
.fs-upload{padding:16px;border:2px dashed #93c5fd;border-radius:10px;background:#f8fafc;margin-bottom:18px}
.fs-upload-row{display:flex;flex-wrap:wrap;gap:10px;align-items:center}
.fs-upload-row input[type=file]{flex:1;min-width:220px}
.fs-table{width:100%;border-collapse:collapse}
.fs-table th,.fs-table td{padding:10px;border-bottom:1px solid #e2e8f0;text-align:left}
.fs-table th{color:#475569;font-size:.82em;text-transform:uppercase}
.fs-table td:nth-child(2),.fs-table th:nth-child(2){text-align:right;white-space:nowrap}
.fs-table td:nth-child(3),.fs-table th:nth-child(3){text-align:center;white-space:nowrap}
.fs-download{display:inline-block;padding:6px 12px;border-radius:6px;background:#2563eb;color:#fff;text-decoration:none;font-weight:700;font-size:.85em}
.fs-empty{text-align:center;padding:24px;color:#64748b}
/* Hardware */
.hw-summary{background:#eef2ff;color:#3730a3;padding:12px 16px;border-radius:8px;margin-bottom:18px;font-weight:600}
.hw-grid{display:grid;grid-template-columns:repeat(auto-fit,minmax(220px,1fr));gap:14px}
.hw-section{margin:22px 0 12px;color:#1e293b;font-size:1.02em;padding-bottom:6px;border-bottom:1px solid #e2e8f0}
.hw-hint{display:block;margin-top:5px;color:#0369a1;font-size:.8em;line-height:1.35}
.hw-spi-help{align-self:end}
.hw-spi-help .btn{width:100%}
.hw-check{display:flex;align-items:center;gap:9px;padding:11px 0;color:#1e293b;font-weight:600}
.gpio-grid{display:grid;grid-template-columns:repeat(auto-fit,minmax(110px,1fr));gap:8px;margin-top:12px}
.gpio-item{padding:9px;border-radius:7px;background:#f1f5f9;color:#334155;font-size:.82em}
.gpio-used{background:#dbeafe;color:#1e40af;font-weight:700}
.gpio-reserved{background:#fee2e2;color:#991b1b}
.gpio-warning{border:1px solid #f59e0b}
.pinout-wrap{margin-top:24px;padding:18px;background:#f8fafc;border:1px solid #e2e8f0;border-radius:12px;overflow-x:auto}
.pinout-title{text-align:center;color:#1e293b;font-weight:700;margin-bottom:4px}
.pinout-note{text-align:center;color:#64748b;font-size:.8em;margin-bottom:14px}
.pinout-board{display:grid;grid-template-columns:minmax(150px,1fr) minmax(150px,220px) minmax(150px,1fr);gap:10px;align-items:stretch;min-width:500px;max-width:720px;margin:0 auto}
.pin-column{display:flex;flex-direction:column;justify-content:space-around;gap:4px}
.board-pin{display:flex;align-items:center;gap:7px;min-height:28px;padding:3px 7px;border-radius:6px;background:#e2e8f0;color:#334155;font-size:.76em}
.pin-column-left .board-pin{justify-content:flex-end;text-align:right}
.pin-column-right .board-pin{justify-content:flex-start}
.pin-pad{width:13px;height:13px;border-radius:50%;background:#94a3b8;border:2px solid #fff;box-shadow:0 0 0 1px #64748b;flex:0 0 auto}
.pin-name{font-weight:700}.pin-role{font-size:.9em;opacity:.8}
.board-pin.used{background:#dbeafe;color:#1e40af}.board-pin.used .pin-pad{background:#2563eb}
.board-pin.reserved{background:#fee2e2;color:#991b1b}.board-pin.reserved .pin-pad{background:#dc2626}
.board-pin.warning{outline:1px solid #f59e0b}.board-pin.warning .pin-pad{background:#f59e0b}
.board-pin.power{background:#dcfce7;color:#166534}.board-pin.power .pin-pad{background:#16a34a}
.board-pin.control{background:#f1f5f9;color:#475569}.board-pin.control .pin-pad{background:#64748b}
.board-body{position:relative;min-height:470px;border:5px solid #075985;border-radius:15px;background:linear-gradient(90deg,#0369a1,#0284c7 48%,#0369a1);box-shadow:inset 0 0 0 2px rgba(255,255,255,.15),0 8px 20px rgba(15,23,42,.18);overflow:hidden}
.board-antenna{height:58px;margin:12px 18px 0;border-radius:8px 8px 3px 3px;background:repeating-linear-gradient(90deg,#d4a72c 0 5px,#111827 5px 9px);border:3px solid #cbd5e1}
.board-chip{width:74%;height:105px;margin:35px auto 0;border-radius:8px;background:#111827;border:4px solid #475569;color:#e2e8f0;display:flex;align-items:center;justify-content:center;text-align:center;font-size:.8em;font-weight:700;line-height:1.4;box-shadow:0 5px 12px rgba(0,0,0,.3)}
.board-profile{position:absolute;left:8px;right:8px;bottom:82px;text-align:center;color:#e0f2fe;font-size:.7em;font-weight:700}
.board-usb{position:absolute;bottom:-4px;left:50%;transform:translateX(-50%);width:72px;height:45px;border-radius:8px 8px 0 0;background:linear-gradient(#d1d5db,#64748b);border:4px solid #334155}
.board-led{position:absolute;width:10px;height:10px;border-radius:50%;background:#22c55e;box-shadow:0 0 7px #86efac;right:16px;bottom:62px}
.pinout-legend{display:flex;flex-wrap:wrap;justify-content:center;gap:8px 14px;margin-top:14px;font-size:.78em;color:#475569}
.legend-dot{display:inline-block;width:10px;height:10px;border-radius:50%;margin-right:4px;vertical-align:-1px}
/* LD2410C radar */
.radar-layout{display:grid;grid-template-columns:minmax(300px,1.35fr) minmax(230px,.65fr);gap:18px;align-items:start}
.radar-panel{padding:18px;border-radius:14px;background:radial-gradient(circle at 50% 55%,#123c49 0,#071b26 52%,#030b12 100%);box-shadow:inset 0 0 30px rgba(45,212,191,.12)}
.radar-scope{display:block;width:100%;max-width:520px;margin:0 auto;filter:drop-shadow(0 0 8px rgba(45,212,191,.16))}
.radar-sector{fill:rgba(20,184,166,.09);stroke:rgba(45,212,191,.38);stroke-width:1.5}
.radar-ring{fill:none;stroke:rgba(94,234,212,.3);stroke-width:1.5;stroke-dasharray:4 5}
.radar-axis{stroke:rgba(94,234,212,.24);stroke-width:1}
.radar-sweep{stroke:#5eead4;stroke-width:2;filter:drop-shadow(0 0 6px #2dd4bf);transform-origin:210px 210px;animation:radarSweep 2.7s ease-in-out infinite alternate}
@keyframes radarSweep{from{transform:rotate(-60deg)}to{transform:rotate(60deg)}}
.radar-target{stroke:#fff;stroke-width:2;transition:cx .25s,cy .25s,r .25s;filter:drop-shadow(0 0 8px currentColor)}
.radar-target-moving{fill:#fb7185;color:#fb7185}.radar-target-stationary{fill:#60a5fa;color:#60a5fa}
.radar-origin{fill:#f8fafc;stroke:#2dd4bf;stroke-width:4}
.radar-range-label{fill:#99f6e4;font-size:11px;opacity:.78}
.radar-legend{display:flex;justify-content:center;gap:18px;color:#d1fae5;font-size:.82em;margin-top:8px;flex-wrap:wrap}
.radar-legend i{display:inline-block;width:11px;height:11px;border-radius:50%;margin-right:5px}
.radar-status-grid{display:grid;grid-template-columns:1fr 1fr;gap:10px}
.radar-stat{padding:13px;border-radius:10px;background:#f1f5f9;color:#334155}
.radar-stat-wide{grid-column:1/-1}.radar-stat-label{font-size:.74em;text-transform:uppercase;color:#64748b;font-weight:700;letter-spacing:.04em}
.radar-stat-value{font-size:1.35em;font-weight:800;margin-top:4px;color:#0f172a}.radar-stat small{display:block;color:#64748b;margin-top:3px}
.radar-presence{margin-bottom:12px;padding:14px;border-radius:10px;text-align:center;background:#dcfce7;color:#166534;font-size:1.15em;font-weight:800}
.radar-presence.active{background:#fee2e2;color:#991b1b;animation:pulse 1.2s infinite}
.radar-presence.unavailable{background:#e2e8f0;color:#475569;animation:none}
.radar-note{margin-top:16px;color:#475569;font-size:.86em;line-height:1.55}
@media(max-width:700px){
  body{padding:8px}.container{padding:16px}.tabs{overflow-x:auto}.tab-btn{padding:9px 12px;white-space:nowrap}
  .language-control{justify-content:center;margin-top:-10px}
  .pinout-board{grid-template-columns:145px 135px 145px;gap:5px}.board-body{min-height:450px}
  .serial-status{width:100%;margin-left:0}.serial-terminal{height:360px}
  .fs-summary{grid-template-columns:1fr}.fs-table th:first-child,.fs-table td:first-child{word-break:break-all}
  .radar-layout{grid-template-columns:1fr}.radar-panel{padding:8px}
}
</style>
</head>
<body>
<div class="container">
  <h1>&#127968; ESP32 HA Kit</h1>
  <p class="subtitle" id="subtitleText">MQTT &bull; Home Assistant</p>
  <div class="language-control">
    <label for="uiLanguage">Limba interfeței</label>
    <select id="uiLanguage" onchange="saveUiLanguage(this.value)">
      <option value="ro">Română</option>
      <option value="en">English</option>
    </select>
  </div>

  <div class="tabs">
    <button class="tab-btn active" onclick="showTab('monitor',this)">&#128202; Dashboard</button>
    <button class="tab-btn" onclick="showTab('sensors',this)">&#127899; Config HW</button>
    <button class="tab-btn" id="radarTabButton" style="display:none" onclick="showTab('radar',this)">&#128225; Radar LD2410C</button>
    <button class="tab-btn" onclick="showTab('mqtt',this)">&#128268; MQTT</button>
    <button class="tab-btn" onclick="showTab('wifi',this)">&#128225; WiFi</button>
    <button class="tab-btn" id="communicationTabButton" style="display:none"
            onclick="showTab('communication',this)">&#128225; Comunicare IoT</button>
    <button class="tab-btn" onclick="showTab('hardware',this)">&#128295; Hardware</button>
    <button class="tab-btn" onclick="showTab('files',this)">&#128193; Fisiere</button>
    <button class="tab-btn" onclick="showTab('serial',this)">&#9000; Serial Log</button>
    <button class="tab-btn" onclick="showTab('board',this)">&#128203; Info Placa</button>
  </div>

  <!-- DASHBOARD TAB -->
  <div id="monitor-tab" class="tab active">
    <div class="mqtt-bar mqtt-unknown" id="mqttBar">MQTT: se verifica...</div>

    <div class="cards">
      <!-- Temperature -->
      <div class="card card-temp" id="tempCard" style="display:none">
        <div class="card-label">Temperatura</div>
        <div class="card-value" id="tempVal">--</div>
        <div class="card-unit">&deg;C &nbsp;|&nbsp; <span id="tempModel">DHT11</span> &bull; <span id="tempPin">GPIO--</span></div>
        <div class="card-note" id="tempNote"></div>
      </div>

      <!-- Humidity -->
      <div class="card card-hum" id="humCard" style="display:none">
        <div class="card-label">Umiditate</div>
        <div class="card-value" id="humVal">--</div>
        <div class="card-unit">% &nbsp;|&nbsp; <span id="humModel">DHT11</span> &bull; <span id="humPin">GPIO--</span></div>
        <div class="card-note" id="humNote"></div>
      </div>

      <!-- Motion -->
      <div class="card card-motion" id="motionCard" style="display:none">
        <div class="card-label">Senzor Miscare</div>
        <div class="motion-circle" id="motionCircle">&#10003;</div>
        <div id="motionText" style="font-size:1.1em;font-weight:700">Fara miscare</div>
        <div style="font-size:.8em;opacity:.8;margin-top:4px">HC-SR501 &bull; <span id="dashPirPin">GPIO--</span></div>
      </div>

      <!-- LD2410C radar -->
      <div class="card card-radar" id="radarCard" style="display:none">
        <div class="card-label">Radar LD2410C</div>
        <div class="relay-state" id="radarCardState">--</div>
        <div class="card-note" id="radarCardDetail">--</div>
        <div style="font-size:.8em;opacity:.8;margin-top:4px">UART &bull; RX <span id="radarCardRx">GPIO--</span></div>
        <button class="card-link" onclick="showTab('radar', document.getElementById('radarTabButton'))">Detalii radar</button>
      </div>

      <!-- Digital input -->
      <div class="card card-input" id="inputCard" style="display:none">
        <div class="card-label">Buton / intrare digitala</div>
        <div class="relay-state" id="inputState">--</div>
        <div style="font-size:.8em;opacity:.8;margin-top:4px"><span id="dashInputPin">GPIO--</span></div>
      </div>

      <!-- Relay -->
      <div class="card card-relay" id="relayCard" style="display:none">
        <div class="card-label">Releu SSR</div>
        <div class="relay-state" id="relayVal">OFF</div>
        <div style="font-size:.8em;opacity:.8;margin-bottom:6px"><span id="dashRelayPin">GPIO--</span> &bull; configurabil</div>
        <div class="relay-btns">
          <button onclick="setRelay(1)">&#9889; ON</button>
          <button onclick="setRelay(0)">&#9898; OFF</button>
        </div>
      </div>

      <!-- RGB LED onboard -->
      <div class="card card-rgb" id="rgbCard">
        <div class="card-label">LED RGB Onboard</div>
        <div class="rgb-preview" id="rgbPreview"></div>
        <div class="relay-state" id="rgbState">OFF</div>
        <div class="rgb-controls">
          <input type="color" id="rgbColor" value="#0080ff" aria-label="Culoare LED">
          <input type="range" id="rgbBrightness" min="0" max="100" value="25" aria-label="Luminozitate LED">
        </div>
        <div class="rgb-meta"><span id="rgbHex">#0080FF</span> &bull; <span id="rgbBrightnessValue">25%</span> &bull; <span id="rgbPin">GPIO--</span></div>
        <div class="relay-btns">
          <button onclick="setRgbLed(1)">ON</button>
          <button onclick="setRgbLed(0)">OFF</button>
        </div>
        <div class="rgb-blink">
          <label><input type="checkbox" id="rgbBlink"> <span>Test blink</span></label>
          <label for="rgbBlinkInterval">Interval aprindere / stingere (ms)</label>
          <input type="number" id="rgbBlinkInterval" min="100" max="60000" step="1" value="500" required aria-describedby="rgbBlinkHelp">
          <div class="rgb-meta" id="rgbBlinkHelp">100–60000 ms. La 500 ms: aprins 0,5 s, stins 0,5 s. Testul se opreste la repornirea placii.</div>
          <div class="rgb-meta" id="rgbError" role="status" aria-live="polite"></div>
        </div>
      </div>
    </div>

    <div class="info-box" id="blePanel" style="display:none;margin-bottom:18px">
      <h3>Bluetooth LE — Control LED</h3>
      <p id="bleStatus" role="status" aria-live="polite"></p>
      <form id="bleForm" onsubmit="saveBleConfig(event)">
        <label><input type="checkbox" id="bleEnabled"> <span>Activeaza BLE</span></label>
        <div class="form-group" style="margin-top:10px">
          <label class="form-label" for="bleName">Nume vizibil pe telefon</label>
          <input class="form-input" id="bleName" value="ESP32-HA-Kit" maxlength="20"
                 pattern="[A-Za-z0-9_-]{1,20}" required aria-describedby="bleNameHelp">
          <small id="bleNameHelp">1–20 caractere: litere, cifre, cratima sau underscore.</small>
        </div>
        <button class="btn btn-primary" id="bleSave" type="submit">Salveaza BLE si reporneste</button>
      </form>
      <p id="bleMessage" role="status" aria-live="polite"></p>
      <p>Control local de test, fara PIN. Cand BLE este activ, un telefon din apropiere poate controla LED-ul.</p>
      <details>
        <summary>Conectare si comenzi de pe telefon</summary>
        <ol style="margin-left:20px">
          <li>Activeaza BLE si salveaza. Dupa repornire, deschide nRF Connect pe telefon si cauta numele placii.</li>
          <li>Conecteaza-te in aplicatie, deschide serviciul UART si scrie o comanda ca Text / UTF-8 in RX (Write).</li>
          <li>Activeaza notificarile TX pentru OK sau ERR. Citeste State pentru starea LED-ului in JSON.</li>
        </ol>
        <p><code>ON</code> / <code>OFF</code> &bull; <code>COLOR #FF0000</code> &bull;
           <code>BRIGHT 25</code> &bull; <code>BLINK 500</code> &bull;
           <code>BLINK OFF</code> &bull; <code>STATUS</code></p>
        <p>O comanda per scriere. ON/OFF opreste blink-ul; culoarea si luminozitatea nu aprind singure LED-ul.</p>
        <p>Service: <code id="bleService" style="overflow-wrap:anywhere"></code><br>
           RX / Write: <code id="bleRx" style="overflow-wrap:anywhere"></code><br>
           TX / Read + Notify: <code id="bleTx" style="overflow-wrap:anywhere"></code><br>
           State / Read: <code id="bleStateUuid" style="overflow-wrap:anywhere"></code></p>
      </details>
    </div>

    <div class="info-box" id="hardwareInfo">
      <strong>&#128268; Cablaj hardware:</strong>
      <ul>
        <li id="wireDhtRow" style="display:none"><span id="wireDhtModel">DHT11</span> DATA &rarr; <span id="wireDht">neconfigurat</span> &nbsp;|&nbsp; VCC=3.3V, GND=GND</li>
        <li id="wirePirRow" style="display:none">PIR HC-SR501 OUT &rarr; <span id="wirePir">neconfigurat</span></li>
        <li id="wireInputRow" style="display:none">Buton / intrare digitala &rarr; <span id="wireInput">neconfigurat</span></li>
        <li id="wireRadarRow" style="display:none">LD2410C: TX radar &rarr; <span id="wireRadarRx">neconfigurat</span> &nbsp;|&nbsp; RX radar &rarr; <span id="wireRadarTx">neconfigurat</span> &nbsp;|&nbsp; VCC=5V</li>
        <li id="wireRelayRow" style="display:none">Releu SSR IN &rarr; <span id="wireRelay">neconfigurat</span></li>
        <li id="wireOledRow" style="display:none">OLED SSD1306 SDA &rarr; <span id="wireSda">neconfigurat</span> &nbsp;|&nbsp; SCL &rarr; <span id="wireScl">neconfigurat</span> <span class="wire-status"></span></li>
        <li id="wireOledSpiRow" style="display:none">OLED SSD1306 SPI: D0/SCK &rarr; <span id="wireSpiSck">neconfigurat</span> &nbsp;|&nbsp; D1/MOSI &rarr; <span id="wireSpiMosi">neconfigurat</span> &nbsp;|&nbsp; CS &rarr; <span id="wireOledCs">neconfigurat</span> &nbsp;|&nbsp; DC &rarr; <span id="wireOledDc">neconfigurat</span> &nbsp;|&nbsp; RES &rarr; <span id="wireOledRst">neconfigurat</span> <span class="wire-status"></span></li>
        <li id="wireHeartbeatRow" style="display:none">LED Heartbeat &rarr; <span id="wireHeartbeat">neconfigurat</span></li>
        <li id="noExternalHardware">Niciun periferic extern detectat sau configurat.</li>
        <li>MQTT publish la fiecare 30s sau la detectie miscare</li>
      </ul>
    </div>
  </div>

  <!-- LD2410C RADAR TAB -->
  <div id="radar-tab" class="tab">
    <div class="mqtt-bar mqtt-unknown" id="radarConnection">LD2410C: se asteapta date UART...</div>
    <div class="radar-layout">
      <div class="radar-panel">
        <svg class="radar-scope" viewBox="0 0 420 420" role="img"
             aria-label="Vizualizare distante radar LD2410C">
          <path class="radar-sector" d="M210 210 L54.1 120 A180 180 0 0 1 365.9 120 Z"></path>
          <circle class="radar-ring" cx="210" cy="210" r="45"></circle>
          <circle class="radar-ring" cx="210" cy="210" r="90"></circle>
          <circle class="radar-ring" cx="210" cy="210" r="135"></circle>
          <circle class="radar-ring" cx="210" cy="210" r="180"></circle>
          <line class="radar-axis" x1="210" y1="210" x2="54.1" y2="120"></line>
          <line class="radar-axis" x1="210" y1="210" x2="365.9" y2="120"></line>
          <line class="radar-axis" x1="210" y1="210" x2="210" y2="30"></line>
          <line class="radar-sweep" x1="210" y1="210" x2="210" y2="30"></line>
          <text class="radar-range-label" x="216" y="168">1.5 m</text>
          <text class="radar-range-label" x="216" y="123">3.0 m</text>
          <text class="radar-range-label" x="216" y="78">4.5 m</text>
          <text class="radar-range-label" x="216" y="34">6.0 m</text>
          <circle id="radarMovingDot" class="radar-target radar-target-moving" cx="202" cy="210" r="8" style="display:none"></circle>
          <circle id="radarStationaryDot" class="radar-target radar-target-stationary" cx="218" cy="210" r="8" style="display:none"></circle>
          <circle class="radar-origin" cx="210" cy="210" r="8"></circle>
          <text class="radar-range-label" x="226" y="215">LD2410C</text>
        </svg>
        <div class="radar-legend">
          <span><i style="background:#fb7185"></i>Tinta in miscare</span>
          <span><i style="background:#60a5fa"></i>Tinta stationara</span>
        </div>
      </div>
      <div>
        <div class="radar-presence unavailable" id="radarPresence">OUT: se asteapta date...</div>
        <div class="radar-status-grid">
          <div class="radar-stat">
            <div class="radar-stat-label">Distanta miscare</div>
            <div class="radar-stat-value" id="radarMovingDistance">--</div>
            <small id="radarMovingEnergy">Energie: --</small>
          </div>
          <div class="radar-stat">
            <div class="radar-stat-label">Distanta stationara</div>
            <div class="radar-stat-value" id="radarStationaryDistance">--</div>
            <small id="radarStationaryEnergy">Energie: --</small>
          </div>
          <div class="radar-stat radar-stat-wide">
            <div class="radar-stat-label">Distanta detectata</div>
            <div class="radar-stat-value" id="radarDetectionDistance">--</div>
            <small id="radarFrameAge">Ultimul cadru: --</small>
            <small id="radarUartDiagnostics">UART brut: --</small>
          </div>
        </div>
        <div class="info-box radar-note">
          <strong>Cablaj UART:</strong> TX radar &rarr; <span id="radarNoteRx">--</span>, RX radar &rarr; <span id="radarNoteTx">--</span>,
          OUT radar &rarr; <span id="radarOutPin">GPIO5</span>, VCC &rarr; 5V si GND comun.
          UART: <span id="radarNoteBaud">256000</span> baud. Driver: MyLD2410 1.2.8.<br>
          Cercul arata distanta fata de senzor. LD2410C nu transmite unghiul sau pozitia
          stanga/dreapta; marcajele sunt afisate pe axa centrala.
        </div>
      </div>
    </div>
  </div>

  <!-- MQTT TAB -->
  <div id="mqtt-tab" class="tab">
    <div class="mqtt-bar mqtt-unknown" id="mqttCfgBar">Verificare status MQTT...</div>

    <h3 style="margin-bottom:14px;color:#1e293b">Configuratie broker MQTT</h3>
    <p style="margin-bottom:16px;color:#64748b;font-size:.9em">
      Setarile sunt salvate in memoria flash a ESP32 si se aplica imediat dupa salvare.
      Home Assistant trebuie sa aiba un broker MQTT activ (ex. Mosquitto add-on).
    </p>

    <div class="form-group">
      <label class="form-label">Adresa IP broker <span style="color:#ef4444">*</span></label>
      <input type="text" id="mqttBroker" class="form-input" placeholder="ex. 192.168.1.100">
    </div>
    <div class="form-group">
      <label class="form-label">Port</label>
      <input type="number" id="mqttPort" class="form-input" placeholder="1883" min="1" max="65535">
    </div>
    <div class="form-group">
      <label class="form-label">Client ID</label>
      <input type="text" id="mqttClientId" class="form-input" placeholder="esp32-ha-kit">
    </div>
    <div class="form-group">
      <label class="form-label">Numar maxim de incercari consecutive</label>
      <input type="number" id="mqttMaxAttempts" class="form-input" value="0" min="0" max="100">
      <small style="color:#64748b;font-size:.82em">
        0 = nelimitat. Dupa atingerea limitei, reconectarea se reia la repornire sau dupa salvarea configuratiei.
      </small>
    </div>
    <div class="form-group">
      <label class="form-label">Utilizator <span style="color:#94a3b8">(optional)</span></label>
      <input type="text" id="mqttUser" class="form-input" placeholder="las gol daca nu e necesar">
    </div>
    <div class="form-group">
      <label class="form-label">Parola <span style="color:#94a3b8">(optional)</span></label>
      <input type="password" id="mqttPass" class="form-input" placeholder="las gol daca nu e necesara">
      <small style="color:#94a3b8;font-size:.82em">Parola nu este afisata dupa salvare; lasa campul gol pentru a pastra parola curenta.</small>
    </div>

    <h3 style="margin:24px 0 14px;color:#1e293b">Configuratie topice MQTT</h3>
    <div class="form-group">
      <label class="form-label">Topic stare senzori</label>
      <input type="text" id="mqttTopicState" class="form-input"
             placeholder="esp32kit/state" maxlength="96">
    </div>
    <div class="form-group">
      <label class="form-label">Topic stare releu</label>
      <input type="text" id="mqttTopicRelayState" class="form-input"
             placeholder="esp32kit/relay/state" maxlength="96">
    </div>
    <div class="form-group">
      <label class="form-label">Topic comanda releu</label>
      <input type="text" id="mqttTopicRelayCommand" class="form-input"
             placeholder="esp32kit/relay/command" maxlength="96">
      <small style="color:#64748b;font-size:.82em">
        Topicele trebuie sa fie distincte si nu pot contine wildcard-urile + sau #.
      </small>
    </div>
    <div class="form-group">
      <label class="form-label">Topic buton</label>
      <input type="text" id="mqttTopicDigitalInput" class="form-input"
             placeholder="esp32kit/input/button" maxlength="96">
    </div>
    <div class="hw-grid">
      <div class="form-group">
        <label class="form-label">Payload apasat</label>
        <input type="text" id="mqttDigitalInputActive" class="form-input"
               placeholder="PRESSED" maxlength="48">
      </div>
      <div class="form-group">
        <label class="form-label">Payload eliberat</label>
        <input type="text" id="mqttDigitalInputInactive" class="form-input"
               placeholder="RELEASED" maxlength="48">
      </div>
    </div>
    <label class="hw-check">
      <input type="checkbox" id="mqttDigitalInputRetain"> MQTT retain
    </label>

    <div class="btn-row">
      <button class="btn btn-primary" onclick="saveMqttCfg()">&#128190; Salveaza si aplica</button>
      <button class="btn" style="background:#64748b;color:#fff;flex:0 0 auto" onclick="loadMqttCfg()">&#8635;</button>
    </div>
    <div class="msg-box" id="mqttMsg"></div>

    <div class="info-box" style="margin-top:18px">
      <strong>&#8505; Topice MQTT folosite:</strong>
      <ul>
        <li><code id="mqttTopicStateInfo">esp32kit/state</code> &mdash; JSON: temperatura, umiditate, miscare, releu</li>
        <li><code id="mqttTopicRelayStateInfo">esp32kit/relay/state</code> &mdash; starea releului (ON / OFF)</li>
        <li><code id="mqttTopicRelayCommandInfo">esp32kit/relay/command</code> &mdash; comanda releu din HA (ON / OFF)</li>
        <li>Auto-discovery Home Assistant publicat la fiecare conectare la broker</li>
      </ul>
    </div>
  </div>

  <!-- WIFI TAB -->
  <div id="wifi-tab" class="tab">
    <div class="wifi-status wifi-ap" id="wifiStatusBox">
      Verificare status WiFi...
    </div>

    <h3 style="margin-bottom:14px;color:#1e293b">Conectare la reteaua WiFi</h3>
    <p style="margin-bottom:16px;color:#64748b;font-size:.9em">
      Salveaza credentialele WiFi &ndash; ESP32 se va reconecta automat la pornire.
      Dupa salvare, brokerul MQTT devine accesibil.
    </p>

    <div class="form-group">
      <label class="form-label">SSID (Nume retea)</label>
      <input type="text" id="wifiSSID" class="form-input" placeholder="Nume retea WiFi">
    </div>
    <div class="form-group">
      <label class="form-label">Parola WiFi</label>
      <input type="password" id="wifiPass" class="form-input" placeholder="Parola WiFi">
    </div>
    <div class="btn-row">
      <button class="btn btn-primary" onclick="saveWifi()">&#128190; Salveaza si conecteaza</button>
      <button class="btn btn-danger" style="flex:0 0 auto" onclick="clearWifi()">&#128465;</button>
    </div>
    <div class="msg-box" id="wifiMsg"></div>

    <div class="info-box" style="margin-top:18px">
      <strong>&#8505; Info:</strong>
      <ul>
        <li>Configuratia este salvata in memoria flash (NVS)</li>
        <li>Daca conectarea esueaza, ESP32 revine in mod Access Point</li>
        <li>Access Point: <strong>ESP32_HAKit</strong> &nbsp;/&nbsp; <strong>12345678</strong></li>
        <li>Adresa IP AP: <strong>192.168.4.1</strong></li>
      </ul>
    </div>
  </div>

  <!-- IOT COMMUNICATION TAB: enabled only for Zigbee-capable boards -->
  <div id="communication-tab" class="tab">
    <div class="mqtt-bar mqtt-unknown" id="communicationStatus">
      Se citeste configuratia radio...
    </div>

    <h3 style="margin-bottom:14px;color:#1e293b">Protocol de comunicare IoT</h3>
    <p style="margin-bottom:16px;color:#64748b;font-size:.9em">
      Selectia este salvata in memoria NVS. Modurile Zigbee si Thread necesita un firmware
      construit explicit cu stack-ul protocolului ales; starea de mai sus indica modul activ real.
    </p>

    <div class="form-group">
      <label class="form-label" for="communicationProtocol">Protocol selectat</label>
      <select id="communicationProtocol" class="form-input" onchange="updateCoordinatorVisibility()">
        <option value="wifi_mqtt">MQTT prin WiFi</option>
        <option value="zigbee">Zigbee</option>
        <option value="thread">Thread</option>
      </select>
    </div>

    <div id="zigbeeCoordinatorConfig" style="display:none">
      <div class="form-group">
        <label class="form-label" for="zigbeeCoordinator">Coordinator / gateway Zigbee</label>
        <select id="zigbeeCoordinator" class="form-input" onchange="renderCoordinatorHelp()">
          <option value="generic">Coordinator Zigbee generic</option>
          <option value="zha">Home Assistant ZHA</option>
          <option value="zigbee2mqtt">Zigbee2MQTT</option>
          <option value="zbbridge_u">SONOFF ZBBridge-U (firmware original)</option>
        </select>
      </div>
      <div class="form-group">
        <label class="form-label" for="zigbeeCoordinatorHost">Adresa portalului coordinatorului</label>
        <input type="text" id="zigbeeCoordinatorHost" class="form-input"
               placeholder="ex. 192.168.1.6 sau zbbridgeu.local">
        <small style="color:#64748b;font-size:.82em">
          Adresa este folosita numai pentru deschiderea portalului de administrare, nu pentru conexiunea radio Zigbee.
        </small>
      </div>
      <div class="form-group">
        <label class="form-label" for="zigbeePairingMode">Mod pairing Zigbee</label>
        <select id="zigbeePairingMode" class="form-input">
          <option value="auto">Automat: conectare sau rejoin la reteaua salvata</option>
          <option value="force_new">Retea noua: sterge asocierea Zigbee la urmatoarea pornire</option>
        </select>
      </div>
      <div class="btn-row" style="margin-top:10px">
        <button class="btn" style="background:#0f766e;color:#fff" onclick="openCoordinatorPortal()">
          Deschide portalul coordinatorului
        </button>
      </div>
      <div class="info-box" id="zigbeeCoordinatorHelp" style="margin-top:14px"></div>
    </div>

    <div class="btn-row">
      <button class="btn btn-primary" onclick="saveCommunicationConfig()">&#128190; Salveaza selectia</button>
      <button class="btn" style="background:#64748b;color:#fff;flex:0 0 auto"
              onclick="loadCommunicationConfig()">&#8635;</button>
    </div>
    <div class="msg-box" id="communicationMsg"></div>

    <div class="info-box" style="margin-top:18px">
      <strong>&#8505; Cerinte:</strong>
      <ul>
        <li><strong>Zigbee:</strong> necesita un coordinator/gateway Zigbee aflat in modul de asociere.</li>
        <li><strong>Thread:</strong> necesita o retea Thread, credencialele ei si un Thread Border Router.</li>
        <li>Pentru control direct din Home Assistant prin Thread este necesar Matter over Thread.</li>
      </ul>
    </div>
  </div>

  <!-- SENSORS TAB -->
  <div id="sensors-tab" class="tab">
    <p style="margin-bottom:16px;color:#64748b;font-size:.9em">
      Selecteaza GPIO pentru fiecare functie. Optiunea <strong>Dezactivat</strong> marcheaza
      perifericul ca neconfigurat. Modificarile sunt validate, salvate in NVS si aplicate dupa restart.
    </p>

    <h3 class="hw-section">Senzori</h3>
    <div class="hw-grid">
      <div class="form-group">
        <label class="form-label">Model DHT</label>
        <select id="hwDhtModel" class="form-input"><option value="11">DHT11</option><option value="22">DHT22 / AM2302</option></select>
      </div>
      <div class="form-group"><label class="form-label">DHT DATA</label><select id="hwDht" class="form-input"></select></div>
      <div class="form-group"><label class="form-label">PIR OUT</label><select id="hwPir" class="form-input"></select></div>
      <div class="form-group"><label class="form-label">Buton / intrare digitala</label><select id="hwDigitalInput" class="form-input"></select></div>
      <div class="form-group">
        <label class="form-label">Mod intrare digitala</label>
        <select id="hwDigitalInputMode" class="form-input">
          <option value="1">INPUT_PULLUP</option>
          <option value="2">INPUT_PULLDOWN</option>
          <option value="0">INPUT fara rezistenta interna</option>
        </select>
      </div>
      <label class="hw-check"><input type="checkbox" id="hwDigitalInputLow"> Buton activ pe LOW</label>
    </div>

    <h3 class="hw-section">Radar LD2410C</h3>
    <div class="hw-grid">
      <label class="hw-check"><input type="checkbox" id="hwRadarEnabled"> Radar LD2410C conectat</label>
      <div class="form-group hw-radar"><label class="form-label">RX ESP32 (TX radar)</label><select id="hwRadarRx" class="form-input"></select></div>
      <div class="form-group hw-radar"><label class="form-label">TX ESP32 (RX radar, optional)</label><select id="hwRadarTx" class="form-input"></select></div>
      <div class="form-group hw-radar">
        <label class="form-label">Viteza UART</label>
        <select id="hwRadarBaud" class="form-input">
          <option value="256000">256000 (implicit)</option>
          <option value="460800">460800</option>
          <option value="230400">230400</option>
          <option value="115200">115200</option>
          <option value="57600">57600</option>
          <option value="38400">38400</option>
          <option value="19200">19200</option>
          <option value="9600">9600</option>
        </select>
      </div>
    </div>

    <h3 class="hw-section">Releu</h3>
    <div class="hw-grid">
      <div class="form-group"><label class="form-label">Releu IN</label><select id="hwRelay" class="form-input"></select></div>
      <label class="hw-check"><input type="checkbox" id="hwRelayLow"> Releu activ pe LOW</label>
    </div>

    <h3 class="hw-section">Display OLED SSD1306</h3>
    <div class="hw-grid">
      <div class="form-group">
        <label class="form-label">Interfata OLED</label>
        <select id="hwOledBus" class="form-input"><option value="0">I2C</option><option value="1">SPI</option></select>
      </div>
      <div class="form-group hw-i2c"><label class="form-label">OLED SDA</label><select id="hwSda" class="form-input"></select></div>
      <div class="form-group hw-i2c"><label class="form-label">OLED SCL</label><select id="hwScl" class="form-input"></select></div>
      <div class="form-group hw-i2c" id="hwOledAddressGroup">
        <label class="form-label">Adresa OLED</label>
        <select id="hwOledAddress" class="form-input"><option value="60">0x3C</option><option value="61">0x3D</option></select>
      </div>
      <div class="form-group hw-spi"><label class="form-label">OLED SPI SCK (D0)</label><select id="hwSpiSck" class="form-input"></select><small class="hw-hint" id="hwSpiSckHint"></small></div>
      <div class="form-group hw-spi"><label class="form-label">OLED SPI MOSI (D1)</label><select id="hwSpiMosi" class="form-input"></select><small class="hw-hint" id="hwSpiMosiHint"></small></div>
      <div class="form-group hw-spi"><label class="form-label">OLED CS</label><select id="hwOledCs" class="form-input"></select><small class="hw-hint" id="hwOledCsHint"></small></div>
      <div class="form-group hw-spi"><label class="form-label">OLED DC</label><select id="hwOledDc" class="form-input"></select><small class="hw-hint" id="hwOledDcHint"></small></div>
      <div class="form-group hw-spi"><label class="form-label">OLED RES (optional)</label><select id="hwOledRst" class="form-input"></select><small class="hw-hint" id="hwOledRstHint"></small></div>
      <div class="form-group hw-spi hw-spi-help">
        <button type="button" class="btn btn-secondary" onclick="applySpiSuggestions()">&#10024; Completeaza pinii recomandati</button>
        <small class="hw-hint">SPI poate folosi orice GPIO de iesire prin matricea GPIO. Pinii marcati <strong>SPI nativ</strong> sunt varianta ideala; DC si RES pot fi orice GPIO liber.</small>
      </div>
    </div>

    <h3 class="hw-section">Altele</h3>
    <div class="hw-grid">
      <div class="form-group"><label class="form-label">LED heartbeat</label><select id="hwHeartbeat" class="form-input"></select></div>
    </div>

    <div class="btn-row">
      <button class="btn btn-primary" onclick="saveHardware()">&#128190; Salveaza si reporneste</button>
      <button class="btn btn-danger" style="flex:0 0 auto" onclick="resetHardware()">Valori implicite</button>
    </div>
    <div class="msg-box" id="hwMsg"></div>
  </div>

  <!-- HARDWARE TAB -->
  <div id="hardware-tab" class="tab">
    <div class="hw-summary" id="hwSummary">Se citeste configuratia hardware...</div>
    <p style="margin-bottom:16px;color:#64748b;font-size:.9em">
      Pinii senzorilor, releului si display-ului se configureaza in tabul Config HW.
    </p>

    <div class="pinout-wrap">
      <div class="pinout-title" id="pinoutTitle">Dispunere pini</div>
      <div class="pinout-note" id="pinoutNote">Vedere de sus. Conectorul USB este reprezentat in partea de jos.</div>
      <div class="pinout-board">
        <div class="pin-column pin-column-left" id="pinoutLeft"></div>
        <div class="board-body">
          <div class="board-antenna"></div>
          <div class="board-chip" id="pinoutChip">ESP32</div>
          <div class="board-profile" id="pinoutProfile">Profil placa</div>
          <div class="board-led"></div>
          <div class="board-usb"></div>
        </div>
        <div class="pin-column pin-column-right" id="pinoutRight"></div>
      </div>
      <div class="pinout-legend">
        <span><i class="legend-dot" style="background:#2563eb"></i>Configurat</span>
        <span><i class="legend-dot" style="background:#94a3b8"></i>Liber</span>
        <span><i class="legend-dot" style="background:#dc2626"></i>Indisponibil</span>
        <span><i class="legend-dot" style="background:#f59e0b"></i>Avertisment</span>
        <span><i class="legend-dot" style="background:#16a34a"></i>Alimentare</span>
      </div>
    </div>

    <h3 style="margin-top:24px;color:#1e293b">Inventar GPIO</h3>
    <p style="color:#64748b;font-size:.85em;margin-top:4px">Pinii de flash si cei neexpusi pe placa sunt blocati. Pinii de boot sau USB sunt permisi, dar marcati cu avertisment.</p>
    <div class="gpio-grid" id="gpioGrid"></div>
  </div>

  <!-- SPIFFS FILES TAB -->
  <div id="files-tab" class="tab">
    <div class="fs-summary">
      <div class="fs-stat">Capacitate<strong id="fsTotal">-</strong></div>
      <div class="fs-stat">Utilizat<strong id="fsUsed">-</strong></div>
      <div class="fs-stat">Liber<strong id="fsFree">-</strong></div>
    </div>

    <div class="fs-upload">
      <div class="fs-upload-row">
        <input type="file" id="fsUploadFile">
        <button class="btn btn-primary" style="flex:0 0 auto" onclick="uploadSpiffsFile()">
          Incarca fisier
        </button>
        <button class="btn" style="background:#64748b;color:#fff;flex:0 0 auto" onclick="loadSpiffsFiles()">
          Actualizeaza
        </button>
      </div>
      <div class="msg-box" id="fsMsg"></div>
      <p style="margin-top:10px;color:#64748b;font-size:.82em">
        Fisierul este salvat in SPIFFS. Un fisier existent cu acelasi nume va fi suprascris.
      </p>
    </div>

    <div style="overflow-x:auto">
      <table class="fs-table">
        <thead><tr><th>Nume fisier</th><th>Dimensiune</th><th>Actiune</th></tr></thead>
        <tbody id="fsFileList"><tr><td colspan="3" class="fs-empty">Se citeste continutul SPIFFS...</td></tr></tbody>
      </table>
    </div>
  </div>

  <!-- SERIAL LOG TAB -->
  <div id="serial-tab" class="tab">
    <div class="serial-toolbar">
      <button class="btn btn-primary" id="serialPauseBtn" onclick="toggleSerialPause()">Pauza</button>
      <button class="btn" style="background:#64748b;color:#fff" onclick="downloadSerialLog()">Descarca</button>
      <button class="btn btn-danger" onclick="clearSerialLog()">Sterge buffer</button>
      <label class="serial-check"><input type="checkbox" id="serialAutoScroll" checked> Auto-scroll</label>
      <span class="serial-status" id="serialStatus">Inactiv</span>
    </div>
    <pre class="serial-terminal" id="serialOutput">Deschide tab-ul pentru a citi jurnalul serial...</pre>
    <div class="info-box" style="margin-top:14px">
      Afisarea este o copie a mesajelor aplicatiei trimise pe USB serial la 115200 baud.
      Placa pastreaza circular ultimii 8 KB in RAM; mesajele vechi sunt suprascrise automat.
    </div>
  </div>

  <!-- BOARD INFO TAB -->
  <div id="board-tab" class="tab">
    <button class="bi-btn" onclick="loadBoardInfo()">&#128260; Incarca informatii placa</button>
    <div id="boardContent" style="display:none">
      <div class="bi-section bi-chip">
        <div class="bi-title">&#128295; Chip</div>
        <div class="bi-grid">
          <div><div class="bi-item-label">Model</div><div class="bi-item-value" id="biChipModel">-</div></div>
          <div><div class="bi-item-label">Profil build</div><div class="bi-item-value" id="biBuildProfile">-</div></div>
          <div><div class="bi-item-label">Revizie</div><div class="bi-item-value" id="biChipRev">-</div></div>
          <div><div class="bi-item-label">Nuclee CPU</div><div class="bi-item-value" id="biCores">-</div></div>
          <div><div class="bi-item-label">Frecventa</div><div class="bi-item-value" id="biFreq">-</div></div>
        </div>
      </div>
      <div class="bi-section bi-iot">
        <div class="bi-title">&#128225; Capabilitati IoT</div>
        <div class="cap-grid">
          <div class="cap-card">
            <div class="cap-head">
              <span class="cap-name">Zigbee</span>
              <span class="cap-status" id="biZigbeeStatus">-</span>
            </div>
            <div class="cap-detail" id="biZigbeeDetail">-</div>
          </div>
          <div class="cap-card">
            <div class="cap-head">
              <span class="cap-name">Thread</span>
              <span class="cap-status" id="biThreadStatus">-</span>
            </div>
            <div class="cap-detail" id="biThreadDetail">-</div>
          </div>
          <div class="cap-card">
            <div class="cap-head">
              <span class="cap-name">Matter</span>
              <span class="cap-status" id="biMatterStatus">-</span>
            </div>
            <div class="cap-detail" id="biMatterDetail">-</div>
          </div>
        </div>
        <div class="cap-note">
          <div id="biCommunicationSummary" style="font-weight:700;margin-bottom:5px"></div>
          Capabilitatea indica suportul placii si al platformei. Firmware-ul curent foloseste MQTT prin WiFi;
          Zigbee, Thread sau Matter necesita un firmware configurat explicit pentru protocolul ales.
        </div>
      </div>
      <div class="bi-section bi-mem">
        <div class="bi-title">&#128190; Memorie</div>
        <div class="bi-grid">
          <div><div class="bi-item-label">Flash</div><div class="bi-item-value" id="biFlash">-</div></div>
          <div><div class="bi-item-label">PSRAM</div><div class="bi-item-value" id="biPsram">-</div></div>
          <div><div class="bi-item-label">Heap liber</div><div class="bi-item-value" id="biFreeHeap">-</div></div>
          <div><div class="bi-item-label">Heap min liber</div><div class="bi-item-value" id="biMinHeap">-</div></div>
        </div>
      </div>
      <div class="bi-section bi-sys">
        <div class="bi-title">&#9881;&#65039; Sistem</div>
        <div class="bi-grid">
          <div><div class="bi-item-label">SDK Version</div><div class="bi-item-value" id="biSdk">-</div></div>
          <div><div class="bi-item-label">MAC Address</div><div class="bi-item-value" id="biMac">-</div></div>
          <div><div class="bi-item-label">Uptime</div><div class="bi-item-value" id="biUptime">-</div></div>
          <div><div class="bi-item-label">Reset Reason</div><div class="bi-item-value" id="biReset">-</div></div>
        </div>
      </div>
      <div class="bi-section bi-sketch">
        <div class="bi-title">&#128230; Program</div>
        <div class="bi-grid">
          <div><div class="bi-item-label">Sketch Size</div><div class="bi-item-value" id="biSketchSize">-</div></div>
          <div><div class="bi-item-label">Spatiu liber</div><div class="bi-item-value" id="biSketchFree">-</div></div>
          <div><div class="bi-item-label">MD5</div><div class="bi-item-value" id="biMd5">-</div></div>
        </div>
      </div>
    </div>
  </div>

  <div class="footer">ESP32 MQTT Home Assistant DIY Kit<span id="footerHardware"></span><br>&copy; Automatic House Systems</div>
</div>

<script>
var currentLanguage = 'ro';
var originalTextNodes = [];
var radarTabActive = false;

var englishText = {
  "Bluetooth LE — Control LED":"Bluetooth LE \u2014 LED control",
  "Activeaza BLE":"Enable BLE",
  "Nume vizibil pe telefon":"Name shown on the phone",
  "1–20 caractere: litere, cifre, cratima sau underscore.":"1\u201320 characters: letters, digits, hyphen or underscore.",
  "Salveaza BLE si reporneste":"Save BLE and restart",
  "Control local de test, fara PIN. Cand BLE este activ, un telefon din apropiere poate controla LED-ul.":"Local test control, without a PIN. When BLE is enabled, a nearby phone can control the LED.",
  "Conectare si comenzi de pe telefon":"Phone connection and commands",
  "Activeaza BLE si salveaza. Dupa repornire, deschide nRF Connect pe telefon si cauta numele placii.":"Enable BLE and save. After restart, open nRF Connect on your phone and scan for the board name.",
  "Conecteaza-te in aplicatie, deschide serviciul UART si scrie o comanda ca Text / UTF-8 in RX (Write).":"Connect in the app, open the UART service and write a Text / UTF-8 command to RX (Write).",
  "Activeaza notificarile TX pentru OK sau ERR. Citeste State pentru starea LED-ului in JSON.":"Enable TX notifications for OK or ERR. Read State for the LED state in JSON.",
  "O comanda per scriere. ON/OFF opreste blink-ul; culoarea si luminozitatea nu aprind singure LED-ul.":"One command per write. ON/OFF stops blinking; color and brightness do not turn on the LED by themselves.",

  'Limba interfeței':'Interface language',
  'Română':'Romanian',
  'Radar LD2410C':'LD2410C Radar',
  'LD2410C: se asteapta date UART...':'LD2410C: waiting for UART data...',
  'Tinta in miscare':'Moving target',
  'Tinta stationara':'Stationary target',
  'Fara prezenta':'No presence',
  'Distanta miscare':'Moving distance',
  'Distanta stationara':'Stationary distance',
  'Distanta detectata':'Detected distance',
  'Energie: --':'Energy: --',
  'Ultimul cadru: --':'Last frame: --',
  'Cablaj UART:':'UART wiring:',
  'Cercul arata distanta fata de senzor. LD2410C nu transmite unghiul sau pozitia stanga/dreapta; marcajele sunt afisate pe axa centrala.':'The circle shows distance from the sensor. The LD2410C does not report angle or left/right position; markers are displayed on the center axis.',
  'MQTT • Home Assistant • DHT11 • PIR • Releu • OLED':'MQTT • Home Assistant • DHT11 • PIR • Relay • OLED',
  'Info Placa':'Board Info',
  'Fisiere':'Files',
  'Capacitate':'Capacity',
  'Utilizat':'Used',
  'Liber':'Free',
  'Incarca fisier':'Upload file',
  'Actualizeaza':'Refresh',
  'Fisierul este salvat in SPIFFS. Un fisier existent cu acelasi nume va fi suprascris.':'The file is stored in SPIFFS. An existing file with the same name will be overwritten.',
  'Nume fisier':'File name',
  'Dimensiune':'Size',
  'Actiune':'Action',
  'Se citeste continutul SPIFFS...':'Reading SPIFFS contents...',
  'Comunicare IoT':'IoT Communication',
  'Se citeste configuratia radio...':'Reading radio configuration...',
  'Protocol de comunicare IoT':'IoT communication protocol',
  'Selectia este salvata in memoria NVS. Modurile Zigbee si Thread necesita un firmware construit explicit cu stack-ul protocolului ales; starea de mai sus indica modul activ real.':'The selection is stored in NVS. Zigbee and Thread require firmware built explicitly with the selected protocol stack; the status above shows the actual active mode.',
  'Protocol selectat':'Selected protocol',
  'Coordinator / gateway Zigbee':'Zigbee coordinator / gateway',
  'Coordinator Zigbee generic':'Generic Zigbee coordinator',
  'Adresa portalului coordinatorului':'Coordinator portal address',
  'Mod pairing Zigbee':'Zigbee pairing mode',
  'Automat: conectare sau rejoin la reteaua salvata':'Automatic: join or rejoin the saved network',
  'Retea noua: sterge asocierea Zigbee la urmatoarea pornire':'New network: erase Zigbee pairing on the next boot',
  'Adresa este folosita numai pentru deschiderea portalului de administrare, nu pentru conexiunea radio Zigbee.':'The address is used only to open the administration portal, not for the Zigbee radio connection.',
  'Deschide portalul coordinatorului':'Open coordinator portal',
  'MQTT prin WiFi':'MQTT over Wi-Fi',
  'Salveaza selectia':'Save selection',
  'Cerinte:':'Requirements:',
  'necesita un coordinator/gateway Zigbee aflat in modul de asociere.':'requires a Zigbee coordinator/gateway in pairing mode.',
  'necesita o retea Thread, credencialele ei si un Thread Border Router.':'requires a Thread network, its credentials, and a Thread Border Router.',
  'Pentru control direct din Home Assistant prin Thread este necesar Matter over Thread.':'Direct control from Home Assistant over Thread requires Matter over Thread.',
  'Temperatura':'Temperature',
  'Umiditate':'Humidity',
  'Senzor Miscare':'Motion Sensor',
  'Fara miscare':'No motion',
  'Releu SSR':'SSR Relay',
  'Releu SSR IN':'SSR relay IN',
  'configurabil':'configurable',
  'Test blink':'Blink test',
  'Interval aprindere / stingere (ms)':'On / off interval (ms)',
  '100–60000 ms. La 500 ms: aprins 0,5 s, stins 0,5 s. Testul se opreste la repornirea placii.':'100–60000 ms. At 500 ms: on for 0.5 s, off for 0.5 s. The test stops when the board restarts.',
  'Culoare LED':'LED color',
  'Luminozitate LED':'LED brightness',
  'Cablaj hardware:':'Hardware wiring:',
  'neconfigurat':'not configured',
  'Niciun periferic extern detectat sau configurat.':'No external peripheral detected or configured.',
  'MQTT publish la fiecare 30s sau la detectie miscare':'MQTT publishes every 30s or when motion is detected',
  'Configuratie broker MQTT':'MQTT broker configuration',
  'Verificare status MQTT...':'Checking MQTT status...',
  'Setarile sunt salvate in memoria flash a ESP32 si se aplica imediat dupa salvare. Home Assistant trebuie sa aiba un broker MQTT activ (ex. Mosquitto add-on).':'Settings are stored in ESP32 flash memory and applied immediately. Home Assistant must have an active MQTT broker, such as the Mosquitto add-on.',
  'Adresa IP broker':'Broker IP address',
  'Numar maxim de incercari consecutive':'Maximum consecutive attempts',
  '0 = nelimitat. Dupa atingerea limitei, reconectarea se reia la repornire sau dupa salvarea configuratiei.':'0 = unlimited. After reaching the limit, retries resume after restart or saving the configuration.',
  'Utilizator':'Username',
  '(optional)':'(optional)',
  'Parola':'Password',
  'Parola nu este afisata dupa salvare; lasa campul gol pentru a pastra parola curenta.':'The password is not displayed after saving; leave the field empty to keep the current password.',
  'Configuratie topice MQTT':'MQTT topic configuration',
  'Topic stare senzori':'Sensor state topic',
  'Topic stare releu':'Relay state topic',
  'Topic comanda releu':'Relay command topic',
  'Topicele trebuie sa fie distincte si nu pot contine wildcard-urile + sau #.':'Topics must be distinct and cannot contain the + or # wildcards.',
  'Salveaza si aplica':'Save and apply',
  'Topice MQTT folosite:':'MQTT topics:',
  'JSON: temperatura, umiditate, miscare, releu':'JSON: temperature, humidity, motion, relay',
  'starea releului (ON / OFF)':'relay state (ON / OFF)',
  'comanda releu din HA (ON / OFF)':'relay command from Home Assistant (ON / OFF)',
  'Auto-discovery Home Assistant publicat la fiecare conectare la broker':'Home Assistant auto-discovery is published on every broker connection',
  'Verificare status WiFi...':'Checking Wi-Fi status...',
  'Conectare la reteaua WiFi':'Connect to the Wi-Fi network',
  'Salveaza credentialele WiFi – ESP32 se va reconecta automat la pornire. Dupa salvare, brokerul MQTT devine accesibil.':'Save the Wi-Fi credentials. The ESP32 reconnects automatically at startup and can then reach the MQTT broker.',
  'SSID (Nume retea)':'SSID (network name)',
  'Parola WiFi':'Wi-Fi password',
  'Salveaza si conecteaza':'Save and connect',
  'Info:':'Information:',
  'Configuratia este salvata in memoria flash (NVS)':'The configuration is stored in flash memory (NVS)',
  'Daca conectarea esueaza, ESP32 revine in mod Access Point':'If the connection fails, the ESP32 returns to Access Point mode',
  'Adresa IP AP:':'AP IP address:',
  'Se citeste configuratia hardware...':'Reading hardware configuration...',
  'Selecteaza GPIO pentru fiecare functie. Optiunea':'Select a GPIO for each function. The',
  'Dezactivat':'Disabled',
  'marcheaza perifericul ca neconfigurat. Modificarile sunt validate, salvate in NVS si aplicate dupa restart.':'option marks the peripheral as not configured. Changes are validated, stored in NVS and applied after restart.',
  'Releu IN':'Relay IN',
  'Adresa OLED':'OLED address',
  'Interfata OLED':'OLED interface',
  'Senzori':'Sensors',
  'Detalii radar':'Radar details',
  'Completeaza pinii recomandati':'Fill in recommended pins',
  'Buton / intrare digitala':'Button / digital input',
  'Releu':'Relay',
  'Altele':'Other',
  'Model DHT':'DHT model',
  'Display OLED SSD1306':'SSD1306 OLED display',
  'Radar LD2410C conectat':'LD2410C radar connected',
  'RX ESP32 (TX radar)':'ESP32 RX (radar TX)',
  'TX ESP32 (RX radar, optional)':'ESP32 TX (radar RX, optional)',
  'Viteza UART':'UART speed',
  '256000 (implicit)':'256000 (default)',
  'Pinii senzorilor, releului si display-ului se configureaza in tabul Config HW.':'Sensor, relay and display pins are configured in the Config HW tab.',
  'OLED RES (optional)':'OLED RES (optional)',
  'Releu activ pe LOW':'Relay active on LOW',
  'Salveaza si reporneste':'Save and restart',
  'Valori implicite':'Default values',
  'Dispunere pini':'Pin layout',
  'Vedere de sus. Conectorul USB este reprezentat in partea de jos.':'Top view. The USB connector is shown at the bottom.',
  'Profil placa':'Board profile',
  'Configurat':'Configured',
  'Liber':'Free',
  'Indisponibil':'Unavailable',
  'Avertisment':'Warning',
  'Alimentare':'Power',
  'Inventar GPIO':'GPIO inventory',
  'Pinii de flash si cei neexpusi pe placa sunt blocati. Pinii de boot sau USB sunt permisi, dar marcati cu avertisment.':'Flash pins and pins not exposed by the board are blocked. Boot and USB pins are allowed but marked with a warning.',
  'Pauza':'Pause',
  'Descarca':'Download',
  'Sterge buffer':'Clear buffer',
  'Inactiv':'Inactive',
  'Deschide tab-ul pentru a citi jurnalul serial...':'Open this tab to read the serial log...',
  'Afisarea este o copie a mesajelor aplicatiei trimise pe USB serial la 115200 baud. Placa pastreaza circular ultimii 8 KB in RAM; mesajele vechi sunt suprascrise automat.':'This is a copy of application messages sent over USB serial at 115200 baud. The board keeps the latest 8 KB in a circular RAM buffer; older messages are overwritten automatically.',
  'Incarca informatii placa':'Load board information',
  'Profil build':'Build profile',
  'Revizie':'Revision',
  'Nuclee CPU':'CPU cores',
  'Frecventa':'Frequency',
  'Capabilitati IoT':'IoT capabilities',
  'Capabilitatea indica suportul placii si al platformei. Firmware-ul curent foloseste MQTT prin WiFi; Zigbee, Thread sau Matter necesita un firmware configurat explicit pentru protocolul ales.':'Capability indicates board and platform support. The current firmware uses MQTT over Wi-Fi; Zigbee, Thread or Matter require firmware explicitly configured for that protocol.',
  'Memorie':'Memory',
  'Heap liber':'Free heap',
  'Heap min liber':'Minimum free heap',
  'Sistem':'System',
  'Program':'Firmware',
  'Spatiu liber':'Free space'
  ,'las gol daca nu e necesar':'leave empty if not required'
  ,'las gol daca nu e necesara':'leave empty if not required'
  ,'Nume retea WiFi':'Wi-Fi network name'
};

function normalizeUiText(value) {
  return value.replace(/\s+/g, ' ').trim();
}

function translateStaticText() {
  if (!originalTextNodes.length) {
    var walker = document.createTreeWalker(document.body, NodeFilter.SHOW_TEXT);
    var node;
    while ((node = walker.nextNode())) {
      if (node.parentElement && !['SCRIPT','STYLE'].includes(node.parentElement.tagName))
        originalTextNodes.push({node:node, value:node.nodeValue});
    }
  }

  originalTextNodes.forEach(function(entry) {
    if (currentLanguage === 'ro') {
      entry.node.nodeValue = entry.value;
      return;
    }
    var source = normalizeUiText(entry.value);
    if (!source) return;
    var plain = source.replace(/^[^A-Za-z0-9]+/, '');
    var prefix = source.slice(0, source.length - plain.length);
    var translated = englishText[source] || englishText[plain];
    if (translated) entry.node.nodeValue = prefix + translated;
  });

  document.querySelectorAll('input[placeholder]').forEach(function(input) {
    if (!input.dataset.roPlaceholder) input.dataset.roPlaceholder = input.placeholder;
    var source = input.dataset.roPlaceholder;
    input.placeholder = currentLanguage === 'en' ? (englishText[source] || source) : source;
  });
  document.documentElement.lang = currentLanguage;
  document.getElementById('uiLanguage').value = currentLanguage;
}

function tr(ro, en) {
  return currentLanguage === 'en' ? (en || englishText[ro] || ro) : ro;
}

function applyUiLanguage(language) {
  currentLanguage = language === 'en' ? 'en' : 'ro';
  translateStaticText();
  updateData();
  if (hardwareData) loadHardwareCfg();
  loadCommunicationConfig();
  var boardContent = document.getElementById('boardContent');
  if (boardContent && boardContent.style.display === 'block') loadBoardInfo();
}

function loadUiLanguage() {
  fetch('/api/ui_config', {cache:'no-store'})
    .then(function(r) { return r.json(); })
    .then(function(d) { applyUiLanguage(d.language); })
    .catch(function() { applyUiLanguage('ro'); });
}

function saveUiLanguage(language) {
  applyUiLanguage(language);
  fetch('/api/ui_config', {
    method:'POST',
    headers:{'Content-Type':'application/x-www-form-urlencoded'},
    body:'language=' + encodeURIComponent(currentLanguage)
  }).catch(function(){});
}

function showTab(name, btn) {
  document.querySelectorAll('.tab').forEach(t => t.classList.remove('active'));
  document.querySelectorAll('.tab-btn').forEach(b => b.classList.remove('active'));
  document.getElementById(name + '-tab').classList.add('active');
  btn.classList.add('active');
  if (name === 'wifi')  loadWifiStatus();
  if (name === 'mqtt')  loadMqttCfg();
  if (name === 'communication') loadCommunicationConfig();
  if (name === 'hardware' || name === 'sensors') loadHardwareCfg();
  if (name === 'files') loadSpiffsFiles();
  radarTabActive = name === 'radar';
  if (radarTabActive) loadRadarData();
  serialTabActive = name === 'serial';
  if (serialTabActive) loadSerialLog();
}

// ---- Dashboard ----
function showEl(id, visible, display) {
  document.getElementById(id).style.display = visible ? (display || 'block') : 'none';
}

function setText(id, text) {
  document.getElementById(id).textContent = text;
}

// Afiseaza pe Dashboard doar perifericele configurate in tabul Config HW.
function renderDashboardConfig(d) {
  var dhtName = 'DHT' + (d.dht_model || 11);
  var pir = Number(d.pir_pin) >= 0;
  var relay = Number(d.relay_pin) >= 0;
  var input = Number(d.digital_input_pin) >= 0;
  var heartbeat = Number(d.heartbeat_pin) >= 0;
  var oledSpi = d.oled_bus === 'spi';

  showEl('tempCard', d.dht_configured);
  showEl('humCard', d.dht_configured);
  showEl('motionCard', pir);
  showEl('radarCard', d.radar_enabled);
  showEl('inputCard', input);
  showEl('relayCard', relay);

  ['tempModel', 'humModel', 'wireDhtModel'].forEach(function(id) { setText(id, dhtName); });
  setText('tempPin', gpioLabel(d.dht_pin));
  setText('humPin', gpioLabel(d.dht_pin));
  var dhtNote = d.dht_configured && !d.dht_available
    ? tr('Fara citire - verifica cablajul', 'No reading - check the wiring') : '';
  setText('tempNote', dhtNote);
  setText('humNote', dhtNote);

  setText('dashPirPin', gpioLabel(d.pir_pin));
  setText('dashRelayPin', gpioLabel(d.relay_pin));
  setText('dashInputPin', gpioLabel(d.digital_input_pin));

  var inputCard = document.getElementById('inputCard');
  inputCard.classList.toggle('active', d.digital_input === true);
  setText('inputState', d.digital_input === null ? '--'
    : d.digital_input ? tr('ACTIV', 'ACTIVE') : tr('INACTIV', 'INACTIVE'));

  var radarCard = document.getElementById('radarCard');
  radarCard.classList.toggle('offline', !d.radar_connected);
  radarCard.classList.toggle('active', !!d.radar_presence);
  setText('radarCardRx', gpioLabel(d.radar_rx_pin));
  if (!d.radar_connected) {
    setText('radarCardState', tr('DECONECTAT', 'DISCONNECTED'));
    setText('radarCardDetail', tr('Niciun cadru UART valid', 'No valid UART frame'));
  } else if (d.radar_presence) {
    var kind = [];
    if (d.radar_moving) kind.push(tr('in miscare', 'moving'));
    if (d.radar_stationary) kind.push(tr('stationar', 'stationary'));
    setText('radarCardState', tr('PREZENTA', 'PRESENCE'));
    setText('radarCardDetail',
      (d.radar_distance_cm !== null ? (Number(d.radar_distance_cm) / 100).toFixed(2) + ' m' : '--') +
      (kind.length ? ' | ' + kind.join(', ') : ''));
  } else {
    setText('radarCardState', tr('LIBER', 'CLEAR'));
    setText('radarCardDetail', tr('Nicio tinta detectata', 'No target detected'));
  }

  showEl('wireDhtRow', d.dht_configured, 'list-item');
  showEl('wirePirRow', pir, 'list-item');
  showEl('wireInputRow', input, 'list-item');
  showEl('wireRadarRow', d.radar_enabled, 'list-item');
  showEl('wireRelayRow', relay, 'list-item');
  showEl('wireOledRow', d.oled_configured && !oledSpi, 'list-item');
  showEl('wireOledSpiRow', d.oled_configured && oledSpi, 'list-item');
  showEl('wireHeartbeatRow', heartbeat, 'list-item');
  setText('wireDht', gpioLabel(d.dht_pin));
  setText('wirePir', gpioLabel(d.pir_pin));
  setText('wireInput', gpioLabel(d.digital_input_pin));
  setText('wireRadarRx', gpioLabel(d.radar_rx_pin));
  setText('wireRadarTx', gpioLabel(d.radar_tx_pin));
  setText('wireRelay', gpioLabel(d.relay_pin));
  setText('wireHeartbeat', gpioLabel(d.heartbeat_pin));
  document.querySelectorAll('.wire-status').forEach(function(el) {
    el.textContent = d.oled_available ? tr('(activ)', '(active)')
                                      : tr('(nu raspunde)', '(not responding)');
  });
  showEl('noExternalHardware',
    !(d.dht_configured || pir || input || d.radar_enabled || relay ||
      d.oled_configured || heartbeat), 'list-item');

  var parts = [];
  if (d.dht_configured) parts.push(dhtName);
  if (pir) parts.push('PIR');
  if (d.radar_enabled) parts.push('LD2410C');
  if (input) parts.push(tr('Buton', 'Button'));
  if (relay) parts.push(tr('Releu', 'Relay'));
  if (d.oled_configured) parts.push('OLED ' + (oledSpi ? 'SPI' : 'I2C'));
  setText('subtitleText', ['MQTT', 'Home Assistant'].concat(parts).join(' \u2022 '));
  setText('footerHardware', parts.length ? ' \u2022 ' + parts.join(' + ') : '');
}

function updateData() {
  fetch('/data')
    .then(r => r.json())
    .then(d => {
      renderDashboardConfig(d);

      document.getElementById('tempVal').textContent = d.temperature !== null ? d.temperature : '--';
      document.getElementById('humVal').textContent  = d.humidity    !== null ? d.humidity    : '--';

      var mc = document.getElementById('motionCard');
      var ci = document.getElementById('motionCircle');
      var mt = document.getElementById('motionText');
      if (d.motion) {
        mc.classList.add('alert');
        ci.classList.add('pulse');
        ci.textContent = '!';
        mt.textContent = tr('MISCARE DETECTATA!', 'MOTION DETECTED!');
      } else {
        mc.classList.remove('alert');
        ci.classList.remove('pulse');
        ci.textContent = '\u2713';
        mt.textContent = tr('Fara miscare', 'No motion');
      }

      document.getElementById('relayVal').textContent = d.relay ? 'ON' : 'OFF';

      var bar = document.getElementById('mqttBar');
      if (d.mqtt_connected) {
        bar.className = 'mqtt-bar mqtt-ok';
        bar.textContent = tr('MQTT: Conectat la broker \u2714', 'MQTT: Connected to broker \u2714');
      } else if (d.mqtt_retry_limit_reached) {
        bar.className = 'mqtt-bar mqtt-err';
        bar.textContent = tr('MQTT: limita de incercari atinsa (',
                             'MQTT: retry limit reached (') +
                          d.mqtt_attempt_count + '/' + d.mqtt_max_attempts + ')';
      } else {
        bar.className = 'mqtt-bar mqtt-err';
        bar.textContent = tr('MQTT: Deconectat \u2014 verifica IP broker si WiFi',
                             'MQTT: Disconnected \u2014 check broker IP and Wi-Fi') +
                          (d.mqtt_max_attempts > 0
                            ? ' (' + d.mqtt_attempt_count + '/' + d.mqtt_max_attempts + ')'
                            : '');
      }
    })
    .catch(function() {
      document.getElementById('mqttBar').className = 'mqtt-bar mqtt-unknown';
      document.getElementById('mqttBar').textContent =
        tr('Dashboard: eroare citire date...', 'Dashboard: data read error...');
    });
}
setInterval(updateData, 2000);
updateData();

// ---- LD2410C radar ----
function setRadarDot(id, visible, distanceCm, energy, x) {
  var dot = document.getElementById(id);
  if (!visible || !distanceCm) {
    dot.style.display = 'none';
    return;
  }
  var distance = Math.max(0, Math.min(600, Number(distanceCm)));
  dot.setAttribute('cx', String(x));
  dot.setAttribute('cy', String(210 - distance / 600 * 180));
  dot.setAttribute('r', String(7 + Math.min(100, Number(energy)) / 18));
  dot.style.display = 'block';
}

function radarDistance(value, active) {
  return active && Number(value) > 0 ? (Number(value) / 100).toFixed(2) + ' m' : '--';
}

function renderRadarData(d) {
  var connection = document.getElementById('radarConnection');
  if (!d.supported) {
    connection.className = 'mqtt-bar mqtt-err';
    connection.textContent = tr('LD2410C este dezactivat. Activeaza-l in tabul Config HW.',
                                'LD2410C is disabled. Enable it in the Config HW tab.');
  } else if (!d.connected && Number(d.received_bytes) === 0) {
    connection.className = 'mqtt-bar mqtt-err';
    connection.textContent = tr('LD2410C: niciun octet pe RX — verifica TX radar si GND.',
                                'LD2410C: no RX bytes — check radar TX and GND.');
  } else if (!d.connected) {
    connection.className = 'mqtt-bar mqtt-unknown';
    connection.textContent = tr('Exista trafic UART, dar MyLD2410 nu a gasit un cadru valid la ',
                                'UART traffic exists, but MyLD2410 found no valid frame at ') +
      d.baud_rate + ' baud';
  } else {
    connection.className = 'mqtt-bar mqtt-ok';
    connection.textContent = 'LD2410C: UART OK | RX GPIO' + d.rx_pin +
      ' | TX GPIO' + d.tx_pin + ' | ' + d.baud_rate + ' baud';
  }

  document.getElementById('radarNoteRx').textContent = gpioLabel(d.rx_pin);
  document.getElementById('radarNoteTx').textContent = gpioLabel(d.tx_pin);
  document.getElementById('radarNoteBaud').textContent = d.baud_rate || '--';

  var presence = document.getElementById('radarPresence');
  var outAvailable = !!d.out_available;
  var outActive = outAvailable && !!d.out_active;
  presence.classList.toggle('active', outActive);
  presence.classList.toggle('unavailable', !outAvailable);
  if (!outAvailable) {
    presence.textContent = tr('OUT: NECONFIGURAT', 'OUT: NOT CONFIGURED');
  } else if (outActive) {
    presence.textContent = 'OUT GPIO' + d.out_pin + ': ' +
      tr('PREZENTA DETECTATA', 'PRESENCE DETECTED');
  } else {
    presence.textContent = 'OUT GPIO' + d.out_pin + ': ' +
      tr('FARA PREZENTA', 'NO PRESENCE');
  }
  document.getElementById('radarOutPin').textContent = outAvailable
    ? 'GPIO' + d.out_pin
    : tr('neconfigurat', 'not configured');

  document.getElementById('radarMovingDistance').textContent =
    radarDistance(d.moving_distance_cm, d.connected && d.moving);
  document.getElementById('radarStationaryDistance').textContent =
    radarDistance(d.stationary_distance_cm, d.connected && d.stationary);
  document.getElementById('radarDetectionDistance').textContent =
    radarDistance(d.detection_distance_cm, d.connected && d.presence);
  document.getElementById('radarMovingEnergy').textContent =
    tr('Energie: ', 'Energy: ') + (d.connected && d.moving ? d.moving_energy + '%' : '--');
  document.getElementById('radarStationaryEnergy').textContent =
    tr('Energie: ', 'Energy: ') + (d.connected && d.stationary ? d.stationary_energy + '%' : '--');
  document.getElementById('radarFrameAge').textContent = d.age_ms === null
    ? tr('Niciun cadru UART primit', 'No UART frame received')
    : tr('Ultimul cadru: ', 'Last frame: ') + d.age_ms + ' ms';
  document.getElementById('radarUartDiagnostics').textContent =
    tr('UART brut: ', 'Raw UART: ') + Number(d.received_bytes || 0) +
    tr(' octeti | ultimul RX: ', ' bytes | last RX: ') +
    (d.last_byte_age_ms === null ? '--' : d.last_byte_age_ms + ' ms');

  setRadarDot('radarMovingDot', d.connected && d.moving,
              d.moving_distance_cm, d.moving_energy, 202);
  setRadarDot('radarStationaryDot', d.connected && d.stationary,
              d.stationary_distance_cm, d.stationary_energy, 218);
}

function loadRadarData() {
  fetch('/api/radar', {cache:'no-store'})
    .then(function(r) { return r.json(); })
    .then(renderRadarData)
    .catch(function() {
      var connection = document.getElementById('radarConnection');
      connection.className = 'mqtt-bar mqtt-unknown';
      connection.textContent = tr('Eroare la citirea datelor radar.',
                                  'Failed to read radar data.');
    });
}

setInterval(function() {
  if (radarTabActive) loadRadarData();
}, 500);

function setRelay(s) {
  fetch('/api/relay?state=' + s)
    .catch(function(){});
}

var rgbRevision = 0;
var rgbLedOn = false;
var rgbUpdateTimer = null;

function rgbHexToValues(hex) {
  return {
    red: parseInt(hex.slice(1, 3), 16),
    green: parseInt(hex.slice(3, 5), 16),
    blue: parseInt(hex.slice(5, 7), 16)
  };
}

function renderRgbLed(d) {
  var card = document.getElementById('rgbCard');
  card.style.display = d.supported ? 'block' : 'none';
  if (!d.supported) return;

  rgbLedOn = !!d.on;
  var hex = '#' + [d.red, d.green, d.blue].map(function(value) {
    return Number(value).toString(16).padStart(2, '0');
  }).join('').toUpperCase();
  document.getElementById('rgbColor').value = hex;
  document.getElementById('rgbBrightness').value = d.brightness;
  document.getElementById('rgbBrightnessValue').textContent = d.brightness + '%';
  document.getElementById('rgbHex').textContent = hex;
  document.getElementById('rgbPin').textContent = d.pin >= 0 ? 'GPIO' + d.pin : 'onboard';
  document.getElementById('rgbBlink').checked = !!d.blink;
  document.getElementById('rgbBlinkInterval').value = d.interval_ms || 500;
  document.getElementById('rgbState').textContent = d.blink ? 'BLINK' : (d.on ? 'ON' : 'OFF');
  var intensity = d.on ? Number(d.brightness) / 100 : 0;
  document.getElementById('rgbPreview').style.background = d.on ? hex : '#000000';
  document.getElementById('rgbPreview').style.boxShadow =
    '0 0 ' + (10 + Math.round(24 * intensity)) + 'px ' + (d.on ? hex : 'rgba(255,255,255,.2)');
}

function loadRgbLed() {
  fetch('/api/rgb_led', {cache:'no-store'})
    .then(function(r) { return r.json(); })
    .then(renderRgbLed)
    .catch(function(){});
}

var rgbRequestBusy = false;
var rgbPendingRequests = [];

function submitRgbLed(body) {
  ++rgbRevision;
  if (rgbRequestBusy) {
    rgbPendingRequests.push(body);
    return;
  }
  rgbRequestBusy = true;
  fetch('/api/rgb_led', {
    method:'POST',
    headers:{'Content-Type':'application/x-www-form-urlencoded'},
    body:body
  })
    .then(function(r) { return r.json().then(function(d) { return {ok:r.ok, data:d}; }); })
    .then(function(result) {
      if (!result.ok || !result.data.led) throw new Error(result.data.error || 'HTTP error');
      if (rgbPendingRequests.length === 0) renderRgbLed(result.data.led);
      document.getElementById('rgbError').textContent = '';
    })
    .catch(function() {
      document.getElementById('rgbError').textContent =
        tr('Comanda LED a esuat. Verifica conexiunea si incearca din nou.',
           'LED command failed. Check the connection and try again.');
    })
    .finally(function() {
      rgbRequestBusy = false;
      if (rgbPendingRequests.length > 0) submitRgbLed(rgbPendingRequests.shift());
    });
}

function sendRgbLed(state) {
  var color = rgbHexToValues(document.getElementById('rgbColor').value);
  var brightness = document.getElementById('rgbBrightness').value;
  var interval = document.getElementById('rgbBlinkInterval');
  // OFF must remain usable even while the interval field contains invalid text.
  if (state === undefined && document.getElementById('rgbBlink').checked &&
      !interval.reportValidity()) return;
  var body = 'red=' + color.red + '&green=' + color.green + '&blue=' + color.blue
    + '&brightness=' + encodeURIComponent(brightness)
    + '&blink=' + (document.getElementById('rgbBlink').checked ? '1' : '0');
  if (interval.checkValidity()) body += '&interval_ms=' + encodeURIComponent(interval.value);
  if (state !== undefined) body += '&state=' + state;
  submitRgbLed(body);
}

function setRgbLed(state) {
  clearTimeout(rgbUpdateTimer);
  document.getElementById('rgbBlink').checked = false;
  rgbLedOn = !!state;
  sendRgbLed(state ? 1 : 0);
}

function scheduleRgbUpdate() {
  var color = document.getElementById('rgbColor').value.toUpperCase();
  var brightness = document.getElementById('rgbBrightness').value;
  document.getElementById('rgbHex').textContent = color;
  document.getElementById('rgbBrightnessValue').textContent = brightness + '%';
  document.getElementById('rgbPreview').style.background = rgbLedOn ? color : '#000000';
  clearTimeout(rgbUpdateTimer);
  rgbUpdateTimer = setTimeout(function() { rgbUpdateTimer = null; sendRgbLed(); }, 120);
}

document.getElementById('rgbBlink').addEventListener('change', function() {
  clearTimeout(rgbUpdateTimer);
  sendRgbLed();
});
document.getElementById('rgbBlinkInterval').addEventListener('change', function() {
  clearTimeout(rgbUpdateTimer);
  sendRgbLed();
});
document.getElementById('rgbColor').addEventListener('input', scheduleRgbUpdate);
document.getElementById('rgbBrightness').addEventListener('input', scheduleRgbUpdate);
loadRgbLed();

// ---- BLE LED configuration and live state ----
var bleConfigLoaded = false;
var bleSaving = false;
var blePollBusy = false;
function loadBleConfig() {
  if (bleSaving || blePollBusy) return;
  blePollBusy = true;
  var revision = rgbRevision;
  fetch('/api/ble_config', {cache:'no-store'})
    .then(function(r) { if (!r.ok) throw new Error('HTTP'); return r.json(); })
    .then(function(d) {
      document.getElementById('blePanel').style.display = d.supported ? 'block' : 'none';
      if (!d.supported) return;
      if (!bleConfigLoaded) {
        document.getElementById('bleEnabled').checked = d.enabled;
        document.getElementById('bleName').value = d.name;
        bleConfigLoaded = true;
      }
      document.getElementById('bleStatus').textContent = !d.enabled
        ? tr('BLE dezactivat', 'BLE disabled')
        : !d.active ? tr('Initializarea BLE a esuat', 'BLE initialization failed')
        : d.connected ? tr('Telefon conectat', 'Phone connected')
        : tr('Disponibil pentru conectare: ', 'Ready to connect: ') + d.name;
      document.getElementById('bleService').textContent = d.service_uuid;
      document.getElementById('bleRx').textContent = d.rx_uuid;
      document.getElementById('bleTx').textContent = d.tx_uuid;
      document.getElementById('bleStateUuid').textContent = d.state_uuid;
      if (revision === rgbRevision && !rgbRequestBusy &&
          !document.getElementById('rgbCard').contains(document.activeElement))
        renderRgbLed(d.led);
    })
    .catch(function() {
      document.getElementById('bleStatus').textContent = tr('Conexiune indisponibila', 'Connection unavailable');
    })
    .finally(function() { blePollBusy = false; });
}
function saveBleConfig(event) {
  event.preventDefault();
  if (bleSaving || !document.getElementById('bleForm').reportValidity()) return;
  bleSaving = true;
  document.getElementById('bleSave').disabled = true;
  var body = 'enabled=' + (document.getElementById('bleEnabled').checked ? '1' : '0')
    + '&name=' + encodeURIComponent(document.getElementById('bleName').value);
  fetch('/api/ble_config', {
    method:'POST', headers:{'Content-Type':'application/x-www-form-urlencoded'}, body:body
  })
    .then(function(r) { if (!r.ok) throw new Error('HTTP'); return r.json(); })
    .then(function(d) {
      if (!d.ok) throw new Error('save');
      document.getElementById('bleMessage').textContent =
        tr('Configuratie salvata. Placa reporneste; pagina se reincarca in 10 secunde.',
           'Configuration saved. The board is restarting; the page will reload in 10 seconds.');
      setTimeout(function() { location.reload(); }, 10000);
    })
    .catch(function() {
      bleSaving = false;
      document.getElementById('bleSave').disabled = false;
      document.getElementById('bleMessage').textContent =
        tr('Salvarea BLE nu a fost confirmata. Verifica conexiunea si reincarca pagina.',
           'BLE save was not confirmed. Check the connection and reload the page.');
    });
}
loadBleConfig();
setInterval(loadBleConfig, 3000);

// ---- IoT Communication ----
function communicationLabel(protocol) {
  if (protocol === 'zigbee') return 'Zigbee';
  if (protocol === 'thread') return 'Thread';
  return tr('MQTT prin WiFi', 'MQTT over Wi-Fi');
}

function renderCommunicationConfig(d) {
  var tabButton = document.getElementById('communicationTabButton');
  tabButton.style.display = d.visible ? '' : 'none';
  if (!d.visible) return;

  var select = document.getElementById('communicationProtocol');
  select.querySelector('option[value="zigbee"]').disabled = !d.zigbee_capable;
  select.querySelector('option[value="thread"]').disabled = !d.thread_capable;
  select.value = d.selected_protocol || 'wifi_mqtt';
  document.getElementById('zigbeeCoordinator').value =
    d.zigbee_coordinator || 'generic';
  document.getElementById('zigbeeCoordinatorHost').value =
    d.zigbee_coordinator_host || '';
  document.getElementById('zigbeePairingMode').value =
    d.zigbee_pairing_mode || 'auto';
  updateCoordinatorVisibility();

  var status = document.getElementById('communicationStatus');
  var selected = communicationLabel(d.selected_protocol);
  var active = communicationLabel(d.active_protocol);
  if (d.firmware_change_required) {
    status.className = 'mqtt-bar mqtt-unknown';
    status.textContent = tr('Selectat: ', 'Selected: ') + selected + ' | ' +
      tr('Activ: ', 'Active: ') + active + ' | ' +
      tr('este necesar firmware compatibil', 'compatible firmware required');
  } else {
    status.className = 'mqtt-bar mqtt-ok';
    status.textContent = tr('Mod activ: ', 'Active mode: ') + active;
  }
}

function updateCoordinatorVisibility() {
  var zigbeeSelected =
    document.getElementById('communicationProtocol').value === 'zigbee';
  document.getElementById('zigbeeCoordinatorConfig').style.display =
    zigbeeSelected ? 'block' : 'none';
  if (zigbeeSelected) renderCoordinatorHelp();
}

function renderCoordinatorHelp() {
  var coordinator = document.getElementById('zigbeeCoordinator').value;
  var help = document.getElementById('zigbeeCoordinatorHelp');
  if (coordinator === 'zbbridge_u') {
    help.style.background = '#fff7ed';
    help.style.borderLeftColor = '#f97316';
    help.style.color = '#9a3412';
    help.innerHTML = '<strong>' +
      tr('Limitare ZBBridge-U:', 'ZBBridge-U limitation:') + '</strong> ' +
      tr('firmware-ul original accepta oficial numai dispozitive SONOFF si din ecosistemul eWeLink. Un dispozitiv Zigbee personalizat pe ESP32-C6 poate sa nu fie acceptat sau recunoscut. Asocierea se porneste din portal cu „+ Add Device”.',
         'the stock firmware officially accepts only SONOFF and eWeLink ecosystem devices. A custom ESP32-C6 Zigbee device may not be accepted or recognized. Start pairing from the portal using \"+ Add Device\".');
  } else if (coordinator === 'zha') {
    help.style.background = '#f0f9ff';
    help.style.borderLeftColor = '#3b82f6';
    help.style.color = '#1e3a5f';
    help.textContent = tr(
      'In Home Assistant deschide ZHA, selecteaza Add device, apoi porneste firmware-ul Zigbee al placii. Placa va cauta automat reteaua aflata in permit join.',
      'In Home Assistant open ZHA, select Add device, then start the board Zigbee firmware. The board automatically searches for the network in permit-join mode.');
  } else if (coordinator === 'zigbee2mqtt') {
    help.style.background = '#f0f9ff';
    help.style.borderLeftColor = '#3b82f6';
    help.style.color = '#1e3a5f';
    help.textContent = tr(
      'In Zigbee2MQTT activeaza Permit join, apoi porneste firmware-ul Zigbee al placii. Nu este necesara adresa IP a coordinatorului in firmware-ul ESP32.',
      'In Zigbee2MQTT enable Permit join, then start the board Zigbee firmware. The coordinator IP address is not required by the ESP32 firmware.');
  } else {
    help.style.background = '#f0f9ff';
    help.style.borderLeftColor = '#3b82f6';
    help.style.color = '#1e3a5f';
    help.textContent = tr(
      'Activeaza permit join pe coordinator si porneste firmware-ul Zigbee al placii. Selectarea profilului nu alege coordinatorul prin IP; asocierea se face direct prin radio.',
      'Enable permit join on the coordinator and start the board Zigbee firmware. Selecting this profile does not choose the coordinator by IP; pairing happens directly over radio.');
  }
}

function openCoordinatorPortal() {
  var host = document.getElementById('zigbeeCoordinatorHost').value.trim();
  if (!host || !/^[A-Za-z0-9.:[\]-]+$/.test(host)) {
    showCommunicationMsg(
      tr('Introdu o adresa IP sau un nume local valid pentru coordinator.',
         'Enter a valid coordinator IP address or local hostname.'),
      'err');
    return;
  }
  window.open('http://' + host, '_blank', 'noopener');
}

function loadCommunicationConfig() {
  fetch('/api/communication_config', {cache:'no-store'})
    .then(function(r) { return r.json(); })
    .then(renderCommunicationConfig)
    .catch(function() {
      document.getElementById('communicationTabButton').style.display = 'none';
    });
}

function saveCommunicationConfig() {
  var protocol = document.getElementById('communicationProtocol').value;
  var coordinator = document.getElementById('zigbeeCoordinator').value;
  var coordinatorHost =
    document.getElementById('zigbeeCoordinatorHost').value.trim();
  var pairingMode = document.getElementById('zigbeePairingMode').value;
  showCommunicationMsg(tr('Se salveaza...', 'Saving...'), 'info');
  fetch('/api/communication_config', {
    method:'POST',
    headers:{'Content-Type':'application/x-www-form-urlencoded'},
    body:'protocol=' + encodeURIComponent(protocol) +
      '&zigbee_coordinator=' + encodeURIComponent(coordinator) +
      '&zigbee_coordinator_host=' + encodeURIComponent(coordinatorHost) +
      '&zigbee_pairing_mode=' + encodeURIComponent(pairingMode)
  })
    .then(function(r) {
      return r.json().then(function(d) { return {ok:r.ok, data:d}; });
    })
    .then(function(result) {
      if (!result.ok) {
        showCommunicationMsg(result.data.error || tr('Eroare la salvare!', 'Error while saving!'), 'err');
        return;
      }
      renderCommunicationConfig({
        visible:true,
        zigbee_capable:true,
        thread_capable:!document.querySelector('option[value="thread"]').disabled,
        selected_protocol:result.data.selected_protocol,
        active_protocol:result.data.active_protocol,
        zigbee_coordinator:result.data.zigbee_coordinator,
        zigbee_coordinator_host:result.data.zigbee_coordinator_host,
        zigbee_pairing_mode:result.data.zigbee_pairing_mode,
        firmware_change_required:result.data.firmware_change_required
      });
      showCommunicationMsg(
        result.data.firmware_change_required
          ? tr('Selectia a fost salvata. Pentru activare trebuie instalat firmware-ul protocolului ales.',
               'Selection saved. Firmware for the selected protocol must be installed to activate it.')
          : tr('Selectia a fost salvata si corespunde modului activ.',
               'Selection saved and it matches the active mode.'),
        result.data.firmware_change_required ? 'info' : 'ok');
    })
    .catch(function() {
      showCommunicationMsg(tr('Eroare la salvare!', 'Error while saving!'), 'err');
    });
}

function showCommunicationMsg(txt, type) {
  var message = document.getElementById('communicationMsg');
  message.textContent = txt;
  message.style.display = 'block';
  message.style.background = type === 'ok' ? '#d1fae5' : type === 'err' ? '#fee2e2' : '#dbeafe';
  message.style.color = type === 'ok' ? '#065f46' : type === 'err' ? '#991b1b' : '#1e40af';
}

loadCommunicationConfig();

// ---- Serial Log ----
var serialCursor = 0;
var serialTabActive = false;
var serialPaused = false;
var serialLoading = false;

function loadSerialLog() {
  if (!serialTabActive || serialPaused || serialLoading) return;
  serialLoading = true;

  fetch('/api/serial_log?since=' + serialCursor, {cache:'no-store'})
    .then(function(r) {
      if (!r.ok) throw new Error('HTTP ' + r.status);
      var next = Number(r.headers.get('X-Log-Next'));
      var dropped = r.headers.get('X-Log-Dropped') === '1';
      return r.text().then(function(text) {
        return {text:text, next:next, dropped:dropped};
      });
    })
    .then(function(data) {
      var output = document.getElementById('serialOutput');
      if (serialCursor === 0) output.textContent = '';
      if (data.dropped)
        output.textContent += tr(
          '\n[Web] O parte din jurnal a fost suprascrisa in buffer.\n',
          '\n[Web] Part of the log was overwritten in the buffer.\n');
      output.textContent += data.text;
      if (output.textContent.length > 50000)
        output.textContent = output.textContent.slice(-50000);
      if (Number.isFinite(data.next)) serialCursor = data.next;
      document.getElementById('serialStatus').textContent =
        tr('Conectat', 'Connected') + ' | cursor ' + serialCursor + ' | ' +
        tr('buffer placa 8 KB', 'board buffer 8 KB');
      if (document.getElementById('serialAutoScroll').checked)
        output.scrollTop = output.scrollHeight;
    })
    .catch(function() {
      document.getElementById('serialStatus').textContent =
        tr('Eroare la citirea jurnalului', 'Error reading the log');
    })
    .finally(function() { serialLoading = false; });
}

function toggleSerialPause() {
  serialPaused = !serialPaused;
  document.getElementById('serialPauseBtn').textContent = serialPaused
    ? tr('Continua', 'Resume') : tr('Pauza', 'Pause');
  document.getElementById('serialStatus').textContent =
    serialPaused ? tr('Actualizare oprita', 'Updates paused')
                 : tr('Se reconecteaza...', 'Reconnecting...');
  if (!serialPaused) loadSerialLog();
}

function clearSerialLog() {
  fetch('/api/serial_log/clear', {method:'POST'})
    .then(function(r) {
      if (!r.ok) throw new Error('HTTP ' + r.status);
      serialCursor = 0;
      document.getElementById('serialOutput').textContent = '';
      document.getElementById('serialStatus').textContent = tr('Buffer sters', 'Buffer cleared');
      loadSerialLog();
    })
    .catch(function() {
      document.getElementById('serialStatus').textContent =
        tr('Stergerea bufferului a esuat', 'Failed to clear the buffer');
    });
}

function downloadSerialLog() {
  var content = document.getElementById('serialOutput').textContent;
  var blob = new Blob([content], {type:'text/plain;charset=utf-8'});
  var link = document.createElement('a');
  link.href = URL.createObjectURL(blob);
  link.download = 'esp32-serial-log.txt';
  link.click();
  setTimeout(function() { URL.revokeObjectURL(link.href); }, 1000);
}

setInterval(loadSerialLog, 1000);

// ---- SPIFFS Files ----
function formatFileSize(bytes) {
  if (bytes < 1024) return bytes + ' B';
  if (bytes < 1048576) return (bytes / 1024).toFixed(1) + ' KB';
  return (bytes / 1048576).toFixed(2) + ' MB';
}

function showSpiffsMessage(message, ok) {
  var box = document.getElementById('fsMsg');
  box.style.display = 'block';
  box.style.background = ok ? '#d1fae5' : '#fee2e2';
  box.style.color = ok ? '#065f46' : '#991b1b';
  box.textContent = message;
}

function loadSpiffsFiles() {
  var list = document.getElementById('fsFileList');
  list.innerHTML = '<tr><td colspan="3" class="fs-empty">' +
    tr('Se citeste continutul SPIFFS...', 'Reading SPIFFS contents...') + '</td></tr>';

  fetch('/api/files', {cache:'no-store'})
    .then(function(r) {
      return r.json().then(function(data) {
        if (!r.ok) throw new Error(data.error || ('HTTP ' + r.status));
        return data;
      });
    })
    .then(function(data) {
      document.getElementById('fsTotal').textContent = formatFileSize(data.total);
      document.getElementById('fsUsed').textContent = formatFileSize(data.used);
      document.getElementById('fsFree').textContent = formatFileSize(data.total - data.used);
      list.textContent = '';

      if (!data.files.length) {
        var emptyRow = list.insertRow();
        var emptyCell = emptyRow.insertCell();
        emptyCell.colSpan = 3;
        emptyCell.className = 'fs-empty';
        emptyCell.textContent = tr('Nu exista fisiere in SPIFFS.', 'There are no files in SPIFFS.');
        return;
      }

      data.files.sort(function(a, b) { return a.name.localeCompare(b.name); });
      data.files.forEach(function(file) {
        var row = list.insertRow();
        row.insertCell().textContent = file.name;
        row.insertCell().textContent = formatFileSize(file.size);
        var actionCell = row.insertCell();
        var link = document.createElement('a');
        link.className = 'fs-download';
        link.href = '/api/files/download?path=' + encodeURIComponent(file.name);
        link.textContent = tr('Descarca', 'Download');
        actionCell.appendChild(link);
      });
    })
    .catch(function(error) {
      list.innerHTML = '';
      var row = list.insertRow();
      var cell = row.insertCell();
      cell.colSpan = 3;
      cell.className = 'fs-empty';
      cell.textContent = tr('Eroare SPIFFS: ', 'SPIFFS error: ') + error.message;
    });
}

function uploadSpiffsFile() {
  var input = document.getElementById('fsUploadFile');
  if (!input.files.length) {
    showSpiffsMessage(tr('Selecteaza mai intai un fisier.', 'Select a file first.'), false);
    return;
  }

  var data = new FormData();
  data.append('file', input.files[0]);
  showSpiffsMessage(tr('Fisierul se incarca...', 'Uploading file...'), true);

  fetch('/api/files/upload', {method:'POST', body:data})
    .then(function(r) {
      return r.json().then(function(response) {
        if (!r.ok) throw new Error(response.error || ('HTTP ' + r.status));
        return response;
      });
    })
    .then(function(response) {
      showSpiffsMessage(
        tr('Fisier incarcat: ', 'File uploaded: ') + response.name +
        ' (' + formatFileSize(response.size) + ')', true);
      input.value = '';
      loadSpiffsFiles();
    })
    .catch(function(error) {
      showSpiffsMessage(tr('Upload esuat: ', 'Upload failed: ') + error.message, false);
    });
}

// ---- MQTT Config ----
function loadMqttCfg() {
  fetch('/api/mqtt_config')
    .then(r => r.json())
    .then(d => {
      document.getElementById('mqttBroker').value   = d.broker   || '';
      document.getElementById('mqttPort').value     = d.port     || 1883;
      document.getElementById('mqttClientId').value = d.client_id || 'esp32-ha-kit';
      document.getElementById('mqttMaxAttempts').value = Number(d.max_attempts || 0);
      document.getElementById('mqttUser').value     = d.user     || '';
      document.getElementById('mqttPass').value     = '';  // parola nu se returneaza
      document.getElementById('mqttTopicState').value =
        d.topic_state || 'esp32kit/state';
      document.getElementById('mqttTopicRelayState').value =
        d.topic_relay_state || 'esp32kit/relay/state';
      document.getElementById('mqttTopicRelayCommand').value =
        d.topic_relay_command || 'esp32kit/relay/command';
      document.getElementById('mqttTopicDigitalInput').value =
        d.topic_digital_input || 'esp32kit/input/button';
      document.getElementById('mqttDigitalInputActive').value =
        d.digital_input_payload_active || 'PRESSED';
      document.getElementById('mqttDigitalInputInactive').value =
        d.digital_input_payload_inactive || 'RELEASED';
      document.getElementById('mqttDigitalInputRetain').checked =
        d.digital_input_retain !== false;
      document.getElementById('mqttTopicStateInfo').textContent =
        d.topic_state || 'esp32kit/state';
      document.getElementById('mqttTopicRelayStateInfo').textContent =
        d.topic_relay_state || 'esp32kit/relay/state';
      document.getElementById('mqttTopicRelayCommandInfo').textContent =
        d.topic_relay_command || 'esp32kit/relay/command';

      var bar = document.getElementById('mqttCfgBar');
      if (d.connected) {
        bar.className = 'mqtt-bar mqtt-ok';
        bar.textContent = tr('MQTT: Conectat la ', 'MQTT: Connected to ') +
                          d.broker + ':' + d.port + ' \u2714';
      } else if (d.retry_limit_reached) {
        bar.className = 'mqtt-bar mqtt-err';
        bar.textContent = tr('MQTT: limita de incercari atinsa (',
                             'MQTT: retry limit reached (') +
                          d.attempt_count + '/' + d.max_attempts + ')';
      } else {
        bar.className = 'mqtt-bar mqtt-err';
        bar.textContent = tr('MQTT: Deconectat de la ', 'MQTT: Disconnected from ') +
                          d.broker + ':' + d.port +
                          (d.max_attempts > 0
                            ? ' (' + d.attempt_count + '/' + d.max_attempts + ')'
                            : '');
      }
    })
    .catch(function() {
      document.getElementById('mqttCfgBar').className = 'mqtt-bar mqtt-unknown';
      document.getElementById('mqttCfgBar').textContent =
        tr('Eroare citire configuratie MQTT', 'Error reading MQTT configuration');
    });
}

function saveMqttCfg() {
  var broker   = document.getElementById('mqttBroker').value.trim();
  var port     = document.getElementById('mqttPort').value.trim() || '1883';
  var clientId = document.getElementById('mqttClientId').value.trim() || 'esp32-ha-kit';
  var maxAttempts = document.getElementById('mqttMaxAttempts').value.trim() || '0';
  var user     = document.getElementById('mqttUser').value.trim();
  var pass     = document.getElementById('mqttPass').value;
  var topicState = document.getElementById('mqttTopicState').value.trim();
  var topicRelayState = document.getElementById('mqttTopicRelayState').value.trim();
  var topicRelayCommand = document.getElementById('mqttTopicRelayCommand').value.trim();
  var topicDigitalInput = document.getElementById('mqttTopicDigitalInput').value.trim();
  var digitalInputActive = document.getElementById('mqttDigitalInputActive').value.trim();
  var digitalInputInactive = document.getElementById('mqttDigitalInputInactive').value.trim();
  var digitalInputRetain = document.getElementById('mqttDigitalInputRetain').checked;

  if (!broker) {
    showMqttMsg(tr('Adresa IP broker este obligatorie!', 'Broker IP address is required!'), 'err');
    return;
  }
  if (!/^\d+$/.test(maxAttempts) || Number(maxAttempts) < 0 || Number(maxAttempts) > 100) {
    showMqttMsg(tr('Numarul de incercari trebuie sa fie intre 0 si 100.',
                   'The retry count must be between 0 and 100.'), 'err');
    return;
  }
  var topics = [topicState, topicRelayState, topicRelayCommand, topicDigitalInput];
  if (topics.some(function(topic) {
    return !topic || topic.length > 96 || /[+#\x00-\x1f\x7f]/.test(topic);
  })) {
    showMqttMsg(
      tr('Topic MQTT invalid: maxim 96 caractere, fara + sau #.',
         'Invalid MQTT topic: maximum 96 characters, without + or #.'),
      'err');
    return;
  }
  if (!digitalInputActive || !digitalInputInactive ||
      digitalInputActive.length > 48 || digitalInputInactive.length > 48 ||
      digitalInputActive === digitalInputInactive ||
      /[\x00-\x1f\x7f]/.test(digitalInputActive + digitalInputInactive)) {
    showMqttMsg('Payload buton invalid.', 'err');
    return;
  }
  if (new Set(topics).size !== topics.length) {
    showMqttMsg(tr('Topicele MQTT trebuie sa fie distincte.',
                   'MQTT topics must be distinct.'), 'err');
    return;
  }

  showMqttMsg(tr('Se salveaza...', 'Saving...'), 'info');

  var body = 'broker=' + encodeURIComponent(broker)
           + '&port='      + encodeURIComponent(port)
           + '&client_id=' + encodeURIComponent(clientId)
           + '&max_attempts=' + encodeURIComponent(maxAttempts)
           + '&user='      + encodeURIComponent(user)
           + '&pass='      + encodeURIComponent(pass)
           + '&topic_state=' + encodeURIComponent(topicState)
           + '&topic_relay_state=' + encodeURIComponent(topicRelayState)
           + '&topic_relay_command=' + encodeURIComponent(topicRelayCommand)
           + '&topic_digital_input=' + encodeURIComponent(topicDigitalInput)
           + '&digital_input_payload_active=' + encodeURIComponent(digitalInputActive)
           + '&digital_input_payload_inactive=' + encodeURIComponent(digitalInputInactive)
           + '&digital_input_retain=' + (digitalInputRetain ? '1' : '0');

  fetch('/api/mqtt_config', {
    method: 'POST',
    headers: {'Content-Type': 'application/x-www-form-urlencoded'},
    body: body
  })
  .then(r => r.json())
  .then(d => {
    showMqttMsg(d.ok ? tr('Salvat! ESP32 se reconecteaza la broker.',
                          'Saved! The ESP32 is reconnecting to the broker.')
                     : (d.error || tr('Eroare!', 'Error!')),
                d.ok ? 'ok' : 'err');
    if (d.ok) setTimeout(loadMqttCfg, 3000);
  })
  .catch(function() {
    showMqttMsg(tr('Eroare la salvare!', 'Error while saving!'), 'err');
  });
}

function showMqttMsg(txt, type) {
  var m = document.getElementById('mqttMsg');
  m.textContent = txt;
  m.style.display = 'block';
  m.style.background = type === 'ok' ? '#d1fae5' : type === 'err' ? '#fee2e2' : '#dbeafe';
  m.style.color      = type === 'ok' ? '#065f46' : type === 'err' ? '#991b1b' : '#1e40af';
  if (type !== 'info') setTimeout(function(){ m.style.display='none'; }, 5000);
}

// ---- WiFi ----
function loadWifiStatus() {
  fetch('/wifi_status')
    .then(r => r.json())
    .then(d => {
      var box = document.getElementById('wifiStatusBox');
      if (d.connected) {
        box.className = 'wifi-status wifi-ok';
        box.innerHTML = '&#10003; ' + tr('Conectat la', 'Connected to') +
                        ' <strong>' + d.ssid + '</strong> &nbsp;|&nbsp; IP: ' + d.ip;
      } else {
        box.className = 'wifi-status wifi-ap';
        box.innerHTML = '&#128225; ' + tr('Mod Access Point', 'Access Point mode') +
                        ' &nbsp;|&nbsp; IP: ' + d.ip;
      }
      if (d.saved_ssid) document.getElementById('wifiSSID').value = d.saved_ssid;
    })
    .catch(function(){});
}

function saveWifi() {
  var ssid = document.getElementById('wifiSSID').value;
  var pass = document.getElementById('wifiPass').value;
  if (!ssid) {
    showMsg(tr('Introduceti SSID!', 'Enter the SSID!'), 'err');
    return;
  }
  showMsg(tr('Se salveaza...', 'Saving...'), 'info');
  fetch('/wifi_config', {
    method: 'POST',
    headers: {'Content-Type': 'application/x-www-form-urlencoded'},
    body: 'ssid=' + encodeURIComponent(ssid) + '&password=' + encodeURIComponent(pass)
  })
  .then(r => r.json())
  .then(d => {
    showMsg(d.success
      ? tr('Configuratie salvata! ESP32 va reporni...', 'Configuration saved! The ESP32 will restart...')
      : tr('SSID invalid!', 'Invalid SSID!'), d.success ? 'ok' : 'err');
  })
  .catch(function() { showMsg(tr('Eroare la salvare!', 'Error while saving!'), 'err'); });
}

function clearWifi() {
  if (!confirm(tr('Stergeti configuratia WiFi salvata?',
                  'Delete the saved Wi-Fi configuration?'))) return;
  fetch('/wifi_clear')
    .then(r => r.json())
    .then(d => {
      showMsg(tr('Configuratia WiFi a fost stearsa!',
                 'Wi-Fi configuration cleared!'), 'ok');
      document.getElementById('wifiSSID').value = '';
      document.getElementById('wifiPass').value = '';
      setTimeout(loadWifiStatus, 800);
    })
    .catch(function() { showMsg(tr('Eroare!', 'Error!'), 'err'); });
}

function showMsg(txt, type) {
  var m = document.getElementById('wifiMsg');
  m.textContent = txt;
  m.style.display = 'block';
  m.style.background = type === 'ok' ? '#d1fae5' : type === 'err' ? '#fee2e2' : '#dbeafe';
  m.style.color      = type === 'ok' ? '#065f46' : type === 'err' ? '#991b1b' : '#1e40af';
  if (type !== 'info') setTimeout(function(){ m.style.display='none'; }, 4000);
}

// ---- Hardware Config ----
var hardwareData = null;

var boardLayouts = {
  wroom: {
    title: 'ESP32 DevKit / WROOM - 30 pini',
    chip: 'ESP32<br>WROOM-32',
    note: 'Vedere de sus, USB jos. Profilul generic WROOM foloseste aranjamentul comun al placii cu 30 de pini.',
    left: [
      {label:'EN',type:'control'}, {label:'GPIO36 / VP',gpio:36}, {label:'GPIO39 / VN',gpio:39},
      {label:'GPIO34',gpio:34}, {label:'GPIO35',gpio:35}, {label:'GPIO32',gpio:32},
      {label:'GPIO33',gpio:33}, {label:'GPIO25',gpio:25}, {label:'GPIO26',gpio:26},
      {label:'GPIO27',gpio:27}, {label:'GPIO14',gpio:14}, {label:'GPIO12',gpio:12},
      {label:'GPIO13',gpio:13}, {label:'GND',type:'power'}, {label:'VIN / 5V',type:'power'}
    ],
    right: [
      {label:'GPIO23',gpio:23}, {label:'GPIO22',gpio:22}, {label:'TX0 / GPIO1',gpio:1},
      {label:'RX0 / GPIO3',gpio:3}, {label:'GPIO21',gpio:21}, {label:'GPIO19',gpio:19},
      {label:'GPIO18',gpio:18}, {label:'GPIO5',gpio:5}, {label:'TX2 / GPIO17',gpio:17},
      {label:'RX2 / GPIO16',gpio:16}, {label:'GPIO4',gpio:4}, {label:'GPIO2',gpio:2},
      {label:'GPIO15',gpio:15}, {label:'GND',type:'power'}, {label:'3V3',type:'power'}
    ]
  },
  c3: {
    title: 'ESP32-C3-DevKitM-1 - headere J1 / J3',
    chip: 'ESP32-C3<br>MINI-1',
    note: 'Vedere de sus, USB jos. Ordinea pinilor urmeaza headerele J1 si J3 ale ESP32-C3-DevKitM-1.',
    left: [
      {label:'GND',type:'power'}, {label:'3V3',type:'power'}, {label:'3V3',type:'power'},
      {label:'GPIO2',gpio:2}, {label:'GPIO3',gpio:3}, {label:'GND',type:'power'},
      {label:'RST',type:'control'}, {label:'GND',type:'power'}, {label:'GPIO0',gpio:0},
      {label:'GPIO1',gpio:1}, {label:'GPIO10',gpio:10}, {label:'GND',type:'power'},
      {label:'5V',type:'power'}, {label:'5V',type:'power'}, {label:'GND',type:'power'}
    ],
    right: [
      {label:'GND',type:'power'}, {label:'TX / GPIO21',gpio:21}, {label:'RX / GPIO20',gpio:20},
      {label:'GND',type:'power'}, {label:'GPIO9',gpio:9}, {label:'GPIO8 / RGB',gpio:8},
      {label:'GND',type:'power'}, {label:'GPIO7',gpio:7}, {label:'GPIO6',gpio:6},
      {label:'GPIO5',gpio:5}, {label:'GPIO4',gpio:4}, {label:'GND',type:'power'},
      {label:'USB D- / GPIO18',gpio:18}, {label:'USB D+ / GPIO19',gpio:19},
      {label:'GND',type:'power'}
    ]
  },
  s3: {
    title: 'ESP32-S3-DevKitC-1 - 44 pini, headere J1 / J3',
    chip: 'ESP32-S3<br>WROOM-1',
    note: 'Vedere de sus, USB jos. Ordinea celor 44 de pini urmeaza headerele J1 si J3 ale ESP32-S3-DevKitC-1 v1.1.',
    left: [
      {label:'3V3',type:'power'}, {label:'3V3',type:'power'}, {label:'RST',type:'control'},
      {label:'GPIO4',gpio:4}, {label:'GPIO5',gpio:5}, {label:'GPIO6',gpio:6},
      {label:'GPIO7',gpio:7}, {label:'GPIO15',gpio:15}, {label:'GPIO16',gpio:16},
      {label:'GPIO17',gpio:17}, {label:'GPIO18',gpio:18}, {label:'GPIO8 / SDA',gpio:8},
      {label:'GPIO3',gpio:3}, {label:'GPIO46',gpio:46}, {label:'GPIO9 / SCL',gpio:9},
      {label:'GPIO10',gpio:10}, {label:'GPIO11',gpio:11}, {label:'GPIO12',gpio:12},
      {label:'GPIO13',gpio:13}, {label:'GPIO14',gpio:14}, {label:'5V',type:'power'},
      {label:'GND',type:'power'}
    ],
    right: [
      {label:'GND',type:'power'}, {label:'TX / GPIO43',gpio:43}, {label:'RX / GPIO44',gpio:44},
      {label:'GPIO1',gpio:1}, {label:'GPIO2',gpio:2}, {label:'GPIO42',gpio:42},
      {label:'GPIO41',gpio:41}, {label:'GPIO40',gpio:40}, {label:'GPIO39',gpio:39},
      {label:'GPIO38 / RGB',gpio:38}, {label:'GPIO37',gpio:37}, {label:'GPIO36',gpio:36},
      {label:'GPIO35',gpio:35}, {label:'GPIO0 / BOOT',gpio:0}, {label:'GPIO45',gpio:45},
      {label:'GPIO48 / RGB',gpio:48}, {label:'GPIO47',gpio:47}, {label:'GPIO21',gpio:21},
      {label:'USB D+ / GPIO20',gpio:20}, {label:'USB D- / GPIO19',gpio:19},
      {label:'GND',type:'power'}, {label:'GND',type:'power'}
    ]
  },
  c6: {
    title: 'ESP32-C6-DevKitC-1 - headere J1 / J3',
    chip: 'ESP32-C6<br>WROOM-1',
    note: 'Vedere de sus, USB jos. Ordinea pinilor urmeaza headerele J1 si J3 ale ESP32-C6-DevKitC-1.',
    left: [
      {label:'3V3',type:'power'}, {label:'RST',type:'control'}, {label:'GPIO4',gpio:4},
      {label:'GPIO5',gpio:5}, {label:'GPIO6',gpio:6}, {label:'GPIO7',gpio:7},
      {label:'GPIO0',gpio:0}, {label:'GPIO1',gpio:1}, {label:'GPIO8 / RGB',gpio:8},
      {label:'GPIO10',gpio:10}, {label:'GPIO11',gpio:11}, {label:'GPIO2',gpio:2},
      {label:'GPIO3',gpio:3}, {label:'5V',type:'power'}, {label:'GND',type:'power'},
      {label:'NC',type:'control'}
    ],
    right: [
      {label:'GND',type:'power'}, {label:'TX / GPIO16',gpio:16}, {label:'RX / GPIO17',gpio:17},
      {label:'GPIO15',gpio:15}, {label:'GPIO23',gpio:23}, {label:'GPIO22',gpio:22},
      {label:'GPIO21',gpio:21}, {label:'GPIO20',gpio:20}, {label:'GPIO19',gpio:19},
      {label:'GPIO18',gpio:18}, {label:'GPIO9',gpio:9}, {label:'GND',type:'power'},
      {label:'USB D+ / GPIO13',gpio:13}, {label:'USB D- / GPIO12',gpio:12},
      {label:'GND',type:'power'}, {label:'NC',type:'control'}
    ]
  },
  c6supermini: {
    title: 'ESP32-C6 Super Mini - 20 pini',
    chip: 'ESP32-C6<br>Super Mini',
    note: 'Vedere de sus, USB sus. GPIO12/13 sunt USB D-/D+, GPIO9 este BOOT, GPIO8 este LED RGB, iar GPIO15 este LED albastru. GPIO21/22/23 si GPIO12/13 sunt pad-uri inferioare.',
    left: [
      {label:'TX / GPIO16',gpio:16}, {label:'RX / GPIO17',gpio:17},
      {label:'GPIO0 / A0',gpio:0}, {label:'GPIO1 / A1',gpio:1},
      {label:'GPIO2 / A2',gpio:2}, {label:'GPIO3 / A3',gpio:3},
      {label:'GPIO4 / SS',gpio:4}, {label:'GPIO5 / MOSI',gpio:5},
      {label:'GPIO6 / MISO',gpio:6}, {label:'GPIO7 / SCK',gpio:7}
    ],
    right: [
      {label:'5V',type:'power'}, {label:'GND',type:'power'}, {label:'3V3',type:'power'},
      {label:'GPIO20 / SDA',gpio:20}, {label:'GPIO19 / SCL',gpio:19},
      {label:'GPIO18',gpio:18}, {label:'GPIO15 / LED',gpio:15},
      {label:'GPIO14',gpio:14}, {label:'GPIO9 / BOOT',gpio:9},
      {label:'GPIO8 / RGB',gpio:8}
    ]
  },
  tzigbee: {
    title: 'LILYGO T-ZIGBEE v1.2 - headere ESP32-C3 / TLSR8258',
    chip: 'ESP32-C3<br>+ TLSR8258',
    note: 'Vedere de sus, USB jos. GPIO0 alimenteaza TLSR8258, iar GPIO18/19 formeaza UART-ul intern Zigbee.',
    left: [
      {label:'3V3',type:'power'}, {label:'RST',type:'control'}, {label:'MTMS / GPIO4',gpio:4},
      {label:'MTDI / GPIO5',gpio:5}, {label:'MTCK / GPIO6',gpio:6},
      {label:'MTDO / GPIO7',gpio:7}, {label:'GPIO8',gpio:8},
      {label:'NC',type:'control'}, {label:'NC',type:'control'}, {label:'NC',type:'control'},
      {label:'TLSR PB4',type:'control'}, {label:'TLSR PB5',type:'control'},
      {label:'TLSR PC0',type:'control'}, {label:'GND',type:'power'},
      {label:'TLSR PC1',type:'control'}, {label:'TLSR PC2',type:'control'},
      {label:'TLSR PC3',type:'control'}, {label:'TLSR PC4',type:'control'},
      {label:'5V',type:'power'}, {label:'NC',type:'control'}, {label:'NC',type:'control'}
    ],
    right: [
      {label:'GND',type:'power'}, {label:'GPIO1',gpio:1}, {label:'USER / GPIO2',gpio:2},
      {label:'TX0 / GPIO21',gpio:21}, {label:'RX0 / GPIO20',gpio:20},
      {label:'NC',type:'control'}, {label:'GND',type:'power'},
      {label:'NC',type:'control'}, {label:'NC',type:'control'}, {label:'NC',type:'control'},
      {label:'NC',type:'control'}, {label:'NC',type:'control'},
      {label:'TLSR PD7',type:'control'}, {label:'TLSR PA1',type:'control'},
      {label:'TLSR PD2',type:'control'}, {label:'TLSR PD3',type:'control'},
      {label:'NC',type:'control'}, {label:'NC',type:'control'}, {label:'NC',type:'control'},
      {label:'NC',type:'control'}, {label:'NC',type:'control'}
    ]
  }
};

function translateHardwareText(value) {
  if (currentLanguage !== 'en' || !value) return value;
  var exact = {
    'LED RGB onboard':'onboard RGB LED',
    'rezervat pentru memoria flash':'reserved for flash memory',
    'neexpus pe ESP32-S3-DevKitC-1':'not exposed on ESP32-S3-DevKitC-1',
    'neexpus pe ESP32-C6-DevKitC-1':'not exposed on ESP32-C6-DevKitC-1',
    'neexpus pe ESP32-C3-DevKitM-1':'not exposed on ESP32-C3-DevKitM-1',
    'neexpus pe LILYGO T-ZIGBEE':'not exposed on LILYGO T-ZIGBEE',
    'alimentare coprocesor Zigbee TLSR8258':'TLSR8258 Zigbee coprocessor power',
    'LED albastru onboard':'onboard blue LED',
    'UART intern catre TLSR8258':'internal UART to TLSR8258',
    'UART RX pentru LD2410C':'UART RX for LD2410C',
    'UART TX pentru LD2410C':'UART TX for LD2410C',
    'buton USER onboard si pin de boot/strapping':'onboard USER button and boot/strapping pin',
    'buton BOOT onboard si pin de boot/strapping':'onboard BOOT button and boot/strapping pin',
    'intrare digitala':'digital input',
    'LED albastru onboard si pin de boot/strapping':'onboard blue LED and boot/strapping pin',
    'USB OTG/JTAG implicit':'default USB OTG/JTAG',
    'UART0 folosit pentru programare/log':'UART0 used for programming/logging',
    'indisponibil pe modulele cu flash/PSRAM Octal':'unavailable on modules with Octal flash/PSRAM',
    'LED RGB onboard pe unele revizii':'onboard RGB LED on some revisions',
    'pin de boot/strapping':'boot/strapping pin',
    'USB-JTAG implicit':'default USB-JTAG',
    'doar intrare':'input only',
    'indisponibil':'unavailable',
    'liber':'free',
    'releu':'relay'
  };
  if (exact[value]) return exact[value];
  return value
    .replace('GPIO invalid pentru acest cip', 'GPIO is invalid for this chip')
    .replace(' este atribuit simultan pentru ', ' is assigned to both ')
    .replace(' si ', ' and ')
    .replace(' nu poate fi iesire', ' cannot be used as an output')
    .replace(' este rezervat pentru memoria flash', ' is reserved for flash memory')
    .replace('scrierea in NVS a esuat', 'failed to write to NVS')
    .replace('SDA si SCL trebuie configurati impreuna sau dezactivati impreuna',
             'SDA and SCL must be configured or disabled together')
    .replace('adresa OLED trebuie sa fie', 'OLED address must be')
    .replace('OLED SPI necesita SCK, MOSI, CS si DC (RST este optional)',
             'OLED SPI requires SCK, MOSI, CS and DC (RST is optional)')
    .replace('interfata OLED este invalida', 'invalid OLED interface')
    .replace('modelul DHT trebuie sa fie DHT11 sau DHT22', 'DHT model must be DHT11 or DHT22')
    .replace('LD2410C necesita pinul RX (TX radar -> RX ESP32)', 'LD2410C requires the RX pin (radar TX -> ESP32 RX)')
    .replace('viteza UART LD2410C este invalida', 'invalid LD2410C UART speed');
}

function gpioLabel(pin) {
  return Number(pin) >= 0 ? 'GPIO' + pin : tr('neconfigurat', 'not configured');
}

function selectedPinRoles() {
  var roles = {};
  var fields = [
    ['hwDht', 'DHT'], ['hwPir', 'PIR'], ['hwRelay', 'releu'],
    ['hwDigitalInput', 'intrare digitala'],
    ['hwHeartbeat', 'heartbeat']
  ];
  if (oledBusIsSpi()) fields = fields.concat(oledSpiFields);
  else fields = fields.concat([['hwSda', 'I2C SDA'], ['hwScl', 'I2C SCL']]);
  if (radarIsEnabled()) fields = fields.concat(radarFields);
  fields.forEach(function(field) {
    var element = document.getElementById(field[0]);
    var pin = element && element.options.length ? Number(element.value) : -1;
    if (pin >= 0) roles[pin] = field[1];
  });
  return roles;
}

function boardLayoutFor(profile) {
  if (profile.indexOf('T-ZIGBEE') >= 0) return boardLayouts.tzigbee;
  if (profile.indexOf('C6-SuperMini') >= 0) return boardLayouts.c6supermini;
  if (profile.indexOf('S3') >= 0) return boardLayouts.s3;
  if (profile.indexOf('C3') >= 0) return boardLayouts.c3;
  if (profile.indexOf('C6') >= 0) return boardLayouts.c6;
  return boardLayouts.wroom;
}

function createBoardPin(pin, side, pinInfo, roles) {
  var item = document.createElement('div');
  item.className = 'board-pin';
  var info = pin.gpio !== undefined ? pinInfo[pin.gpio] : null;
  var role = pin.gpio !== undefined ? roles[pin.gpio] : '';

  if (pin.type) item.classList.add(pin.type);
  if (info && info.reserved) item.classList.add('reserved');
  if (role) item.classList.add('used');
  if (info && info.warning) item.classList.add('warning');

  var pad = document.createElement('span');
  pad.className = 'pin-pad';
  var text = document.createElement('span');
  var name = document.createElement('span');
  name.className = 'pin-name';
  name.textContent = pin.label;
  text.appendChild(name);
  if (role) {
    var roleText = document.createElement('span');
    roleText.className = 'pin-role';
    roleText.textContent = ' | ' + translateHardwareText(role);
    text.appendChild(roleText);
  }

  if (info) {
    var details = [];
    if (info.restriction) details.push(translateHardwareText(info.restriction));
    if (info.warning) details.push(translateHardwareText(info.warning));
    if (!info.output) details.push(tr('doar intrare', 'input only'));
    item.title = details.join(' | ');
  }

  if (side === 'left') {
    item.appendChild(text);
    item.appendChild(pad);
  } else {
    item.appendChild(pad);
    item.appendChild(text);
  }
  return item;
}

function renderBoardPinout() {
  if (!hardwareData) return;
  var layout = boardLayoutFor(hardwareData.profile || '');
  var roles = selectedPinRoles();
  var pinInfo = {};
  hardwareData.pins.forEach(function(pin) { pinInfo[pin.pin] = pin; });

  if (currentLanguage === 'en') {
    document.getElementById('pinoutTitle').textContent = layout.title
      .replace('pini', 'pins').replace('headere', 'headers');
    document.getElementById('pinoutNote').textContent = layout.note
      .replace('Vedere de sus, USB jos.', 'Top view, USB at the bottom.')
      .replace('Profilul generic WROOM foloseste aranjamentul comun al placii cu 30 de pini.',
               'The generic WROOM profile uses the common 30-pin board layout.')
      .replace('Ordinea pinilor urmeaza headerele', 'Pin order follows headers')
      .replace('Ordinea celor 44 de pini urmeaza headerele', 'The 44-pin order follows headers')
      .replace('ale ', 'of ');
  } else {
    document.getElementById('pinoutTitle').textContent = layout.title;
    document.getElementById('pinoutNote').textContent = layout.note;
  }
  document.getElementById('pinoutChip').innerHTML = layout.chip;
  document.getElementById('pinoutProfile').textContent = hardwareData.profile;

  var left = document.getElementById('pinoutLeft');
  var right = document.getElementById('pinoutRight');
  left.innerHTML = '';
  right.innerHTML = '';
  layout.left.forEach(function(pin) { left.appendChild(createBoardPin(pin, 'left', pinInfo, roles)); });
  layout.right.forEach(function(pin) { right.appendChild(createBoardPin(pin, 'right', pinInfo, roles)); });
}

var oledSpiFields = [
  ['hwSpiSck', 'OLED SPI SCK'], ['hwSpiMosi', 'OLED SPI MOSI'],
  ['hwOledCs', 'OLED CS'], ['hwOledDc', 'OLED DC'], ['hwOledRst', 'OLED RST']
];

function oledBusIsSpi() {
  var bus = document.getElementById('hwOledBus');
  return !!bus && bus.value === '1';
}

var radarFields = [['hwRadarRx', 'LD2410C RX'], ['hwRadarTx', 'LD2410C TX']];

function radarIsEnabled() {
  var el = document.getElementById('hwRadarEnabled');
  return !!el && el.checked;
}

// Pini preferati pentru OLED SPI, pe tinta. Primul candidat liber este sugerat.
var spiPinPreferences = {
  'ESP32':    {hwSpiSck:[14,18], hwSpiMosi:[13,23], hwOledCs:[15,5],  hwOledDc:[27,25,33], hwOledRst:[26,25,33]},
  'ESP32-S3': {hwSpiSck:[12],    hwSpiMosi:[11],    hwOledCs:[10],    hwOledDc:[13,16],    hwOledRst:[14,17]},
  'ESP32-C3': {hwSpiSck:[6,4],   hwSpiMosi:[7,5],   hwOledCs:[10,1],  hwOledDc:[1,0],      hwOledRst:[0,2]},
  'ESP32-C6': {hwSpiSck:[6,21],  hwSpiMosi:[7,22],  hwOledCs:[16,20], hwOledDc:[19,23],    hwOledRst:[20,21]}
};
// Pinii IO_MUX nativi ai controlerului SPI (cea mai buna integritate a semnalului).
var spiNativePins = {
  'ESP32':    {hwSpiSck:{14:'HSPI',18:'VSPI'}, hwSpiMosi:{13:'HSPI',23:'VSPI'}, hwOledCs:{15:'HSPI',5:'VSPI'}},
  'ESP32-S3': {hwSpiSck:{12:'FSPI'}, hwSpiMosi:{11:'FSPI'}, hwOledCs:{10:'FSPI'}},
  'ESP32-C3': {hwSpiSck:{6:'FSPI'},  hwSpiMosi:{7:'FSPI'},  hwOledCs:{10:'FSPI'}},
  'ESP32-C6': {hwSpiSck:{6:'FSPI'},  hwSpiMosi:{7:'FSPI'},  hwOledCs:{16:'FSPI'}}
};
var spiSuggestions = {};

function computeSpiSuggestions() {
  spiSuggestions = {};
  if (!hardwareData) return;
  var target = hardwareData.target || '';
  var prefs = spiPinPreferences[target] || {};
  var info = {};
  hardwareData.pins.forEach(function(p) { info[p.pin] = p; });

  // Pinii ocupati de celelalte functii (fara campurile SPI, care se recalculeaza).
  var used = {};
  var roles = selectedPinRoles();
  oledSpiFields.forEach(function(field) {
    var pin = Number(document.getElementById(field[0]).value);
    if (pin >= 0 && roles[pin] === field[1]) delete roles[pin];
  });
  Object.keys(roles).forEach(function(pin) { used[pin] = true; });

  function usable(pin, allowWarning) {
    var p = info[pin];
    return p && !p.reserved && p.output && !used[pin] && (allowWarning || !p.warning);
  }
  oledSpiFields.forEach(function(field) {
    var id = field[0];
    var candidates = (prefs[id] || []).filter(function(pin) { return usable(pin, true); });
    var pin = candidates.length ? candidates[0] : -1;
    if (pin < 0) {
      for (var i = 0; i < hardwareData.pins.length && pin < 0; ++i)
        if (usable(hardwareData.pins[i].pin, false)) pin = hardwareData.pins[i].pin;
    }
    if (pin >= 0) {
      spiSuggestions[id] = pin;
      used[pin] = true;
    }
  });
}

function spiNativeName(id, pin) {
  var native = (spiNativePins[(hardwareData && hardwareData.target) || ''] || {})[id] || {};
  return native[pin] || '';
}

// Reface etichetele dropdown-urilor SPI cu starea live a formularului.
function updateSpiSuggestions() {
  if (!hardwareData) return;
  computeSpiSuggestions();
  var info = {};
  hardwareData.pins.forEach(function(p) { info[p.pin] = p; });
  var roles = selectedPinRoles();
  oledSpiFields.forEach(function(field) {
    var id = field[0];
    var select = document.getElementById(id);
    var current = Number(select.value);
    var suggested = spiSuggestions[id];
    Array.prototype.forEach.call(select.options, function(option) {
      var pin = Number(option.value);
      if (pin < 0) return;
      var p = info[pin] || {};
      var label = 'GPIO' + pin;
      var native = spiNativeName(id, pin);
      if (native) label += ' (' + tr('SPI nativ ', 'native SPI ') + native + ')';
      if (roles[pin] && pin !== current)
        label += tr(' - ocupat: ', ' - assigned: ') + translateHardwareText(roles[pin]);
      if (p.warning)
        label += tr(' - ATENTIE: ', ' - WARNING: ') + translateHardwareText(p.warning);
      if (pin === suggested) label = '\u2605 ' + label + tr(' - recomandat', ' - recommended');
      option.textContent = label;
    });
    var hint = document.getElementById(id + 'Hint');
    if (suggested === undefined) {
      hint.textContent = tr('Nu mai exista pini liberi potriviti.', 'No suitable free pins left.');
    } else if (current === suggested) {
      hint.textContent = tr('\u2714 Pinul recomandat este selectat.', '\u2714 The recommended pin is selected.');
    } else {
      var native = spiNativeName(id, suggested);
      hint.textContent = tr('Recomandat: ', 'Recommended: ') + 'GPIO' + suggested +
        (native ? ' (' + tr('SPI nativ ', 'native SPI ') + native + ')' : '') +
        (id === 'hwOledRst' ? tr(' sau Dezactivat, daca modulul are reset RC',
                                 ' or Disabled, if the module has an RC reset') : '');
    }
  });
}

function applySpiSuggestions() {
  computeSpiSuggestions();
  oledSpiFields.forEach(function(field) {
    var pin = spiSuggestions[field[0]];
    if (pin !== undefined) document.getElementById(field[0]).value = String(pin);
  });
  updateSpiSuggestions();
  renderBoardPinout();
}

function onHardwareFormChange() {
  updateSpiSuggestions();
  renderBoardPinout();
}

function updateOledBusFields() {
  var spi = oledBusIsSpi();
  document.querySelectorAll('.hw-spi').forEach(function(el) {
    el.style.display = spi ? '' : 'none';
  });
  document.querySelectorAll('.hw-i2c').forEach(function(el) {
    el.style.display = spi ? 'none' : '';
  });
}

function updateRadarFields() {
  var enabled = radarIsEnabled();
  document.querySelectorAll('.hw-radar').forEach(function(el) {
    el.style.display = enabled ? '' : 'none';
  });
}

function updateRadarTabButton(enabled) {
  var button = document.getElementById('radarTabButton');
  button.style.display = enabled ? '' : 'none';
  if (!enabled && button.classList.contains('active'))
    showTab('monitor', document.querySelector('.tab-btn'));
}

function bindPinoutPreview() {
  ['hwDht','hwPir','hwRelay','hwDigitalInput','hwHeartbeat','hwSda','hwScl',
   'hwSpiSck','hwSpiMosi','hwOledCs','hwOledDc','hwOledRst',
   'hwRadarRx','hwRadarTx'].forEach(function(id) {
    document.getElementById(id).onchange = onHardwareFormChange;
  });
  document.getElementById('hwRadarEnabled').onchange = function() {
    updateRadarFields();
    onHardwareFormChange();
  };
  document.getElementById('hwOledBus').onchange = function() {
    updateOledBusFields();
    onHardwareFormChange();
  };
}

function fillPinSelect(id, pins, value, needsOutput) {
  var select = document.getElementById(id);
  select.innerHTML = '';
  select.add(new Option(tr('Dezactivat / neconfigurat', 'Disabled / not configured'), '-1'));
  pins.forEach(function(p) {
    if (p.reserved || (needsOutput && !p.output)) return;
    var label = 'GPIO' + p.pin;
    if (!p.output) label += tr(' (doar intrare)', ' (input only)');
    if (p.role && p.pin !== Number(value))
      label += tr(' - ocupat: ', ' - assigned: ') + translateHardwareText(p.role);
    if (p.warning)
      label += tr(' - ATENTIE: ', ' - WARNING: ') + translateHardwareText(p.warning);
    select.add(new Option(label, String(p.pin)));
  });
  select.value = String(value);
}

function updateHardwareLabels(d) {
  document.getElementById('dashPirPin').textContent = gpioLabel(d.pir_pin);
  document.getElementById('dashRelayPin').textContent = gpioLabel(d.relay_pin);
  document.getElementById('wireDht').textContent = gpioLabel(d.dht_pin);
  document.getElementById('wirePir').textContent = gpioLabel(d.pir_pin);
  document.getElementById('wireRelay').textContent = gpioLabel(d.relay_pin);
  document.getElementById('wireHeartbeat').textContent = gpioLabel(d.heartbeat_pin);
  document.getElementById('wireSda').textContent = gpioLabel(d.sda_pin);
  document.getElementById('wireScl').textContent = gpioLabel(d.scl_pin);
  document.getElementById('wireSpiSck').textContent = gpioLabel(d.spi_sck_pin);
  document.getElementById('wireSpiMosi').textContent = gpioLabel(d.spi_mosi_pin);
  document.getElementById('wireOledCs').textContent = gpioLabel(d.oled_cs_pin);
  document.getElementById('wireOledDc').textContent = gpioLabel(d.oled_dc_pin);
  document.getElementById('wireOledRst').textContent = gpioLabel(d.oled_rst_pin);
}

function loadHardwareCfg() {
  fetch('/api/hardware_config')
    .then(r => r.json())
    .then(d => {
      hardwareData = d;
      document.getElementById('hwSummary').textContent =
        tr('Cip: ', 'Chip: ') + d.target + ' | ' +
        tr('Profil build: ', 'Build profile: ') + d.profile + ' | ' +
        d.gpio_count + tr(' pozitii GPIO', ' GPIO positions');
      fillPinSelect('hwDht', d.pins, d.dht_pin, true);
      fillPinSelect('hwPir', d.pins, d.pir_pin, false);
      fillPinSelect('hwRelay', d.pins, d.relay_pin, true);
      fillPinSelect('hwDigitalInput', d.pins, d.digital_input_pin, false);
      fillPinSelect('hwHeartbeat', d.pins, d.heartbeat_pin, true);
      fillPinSelect('hwSda', d.pins, d.sda_pin, true);
      fillPinSelect('hwScl', d.pins, d.scl_pin, true);
      fillPinSelect('hwSpiSck', d.pins, d.spi_sck_pin, true);
      fillPinSelect('hwSpiMosi', d.pins, d.spi_mosi_pin, true);
      fillPinSelect('hwOledCs', d.pins, d.oled_cs_pin, true);
      fillPinSelect('hwOledDc', d.pins, d.oled_dc_pin, true);
      fillPinSelect('hwOledRst', d.pins, d.oled_rst_pin, true);
      document.getElementById('hwOledBus').value = String(d.oled_bus || 0);
      updateOledBusFields();
      fillPinSelect('hwRadarRx', d.pins, d.radar_rx_pin, false);
      fillPinSelect('hwRadarTx', d.pins, d.radar_tx_pin, true);
      document.getElementById('hwRadarEnabled').checked = !!d.radar_enabled;
      document.getElementById('hwRadarBaud').value = String(d.radar_baud || 256000);
      document.getElementById('hwDhtModel').value = String(d.dht_model || 11);
      updateRadarFields();
      updateRadarTabButton(!!d.radar_enabled);
      document.getElementById('hwRelayLow').checked = !!d.relay_active_low;
      document.getElementById('hwDigitalInputLow').checked =
        !!d.digital_input_active_low;
      document.getElementById('hwDigitalInputMode').value =
        String(d.digital_input_mode);
      document.getElementById('hwOledAddress').value = String(d.oled_address);
      updateHardwareLabels(d);
      bindPinoutPreview();
      updateSpiSuggestions();
      renderBoardPinout();

      var grid = document.getElementById('gpioGrid');
      grid.innerHTML = '';
      d.pins.forEach(function(p) {
        var item = document.createElement('div');
        item.className = 'gpio-item';
        if (p.role) item.classList.add('gpio-used');
        if (p.reserved) item.classList.add('gpio-reserved');
        if (p.warning) item.classList.add('gpio-warning');
        var text = 'GPIO' + p.pin + ': ';
        if (p.reserved) text += translateHardwareText(p.restriction || 'indisponibil');
        else if (p.role) text += translateHardwareText(p.role);
        else text += tr('liber', 'free');
        if (!p.output) text += tr(', doar IN', ', input only');
        if (p.warning) text += ' | ' + translateHardwareText(p.warning);
        item.textContent = text;
        grid.appendChild(item);
      });
    })
    .catch(function() {
      showHwMsg(tr('Eroare la citirea configuratiei hardware.',
                   'Error reading the hardware configuration.'), 'err');
    });
}

function saveHardware() {
  var body =
      'dht_pin=' + encodeURIComponent(document.getElementById('hwDht').value)
    + '&pir_pin=' + encodeURIComponent(document.getElementById('hwPir').value)
    + '&relay_pin=' + encodeURIComponent(document.getElementById('hwRelay').value)
    + '&digital_input_pin=' + encodeURIComponent(document.getElementById('hwDigitalInput').value)
    + '&heartbeat_pin=' + encodeURIComponent(document.getElementById('hwHeartbeat').value)
    + '&sda_pin=' + encodeURIComponent(document.getElementById('hwSda').value)
    + '&scl_pin=' + encodeURIComponent(document.getElementById('hwScl').value)
    + '&relay_active_low=' + (document.getElementById('hwRelayLow').checked ? '1' : '0')
    + '&digital_input_active_low=' + (document.getElementById('hwDigitalInputLow').checked ? '1' : '0')
    + '&digital_input_mode=' + encodeURIComponent(document.getElementById('hwDigitalInputMode').value)
    + '&oled_address=' + encodeURIComponent(document.getElementById('hwOledAddress').value)
    + '&oled_bus=' + encodeURIComponent(document.getElementById('hwOledBus').value)
    + '&spi_sck_pin=' + encodeURIComponent(document.getElementById('hwSpiSck').value)
    + '&spi_mosi_pin=' + encodeURIComponent(document.getElementById('hwSpiMosi').value)
    + '&oled_cs_pin=' + encodeURIComponent(document.getElementById('hwOledCs').value)
    + '&oled_dc_pin=' + encodeURIComponent(document.getElementById('hwOledDc').value)
    + '&oled_rst_pin=' + encodeURIComponent(document.getElementById('hwOledRst').value)
    + '&dht_model=' + encodeURIComponent(document.getElementById('hwDhtModel').value)
    + '&radar_enabled=' + (radarIsEnabled() ? '1' : '0')
    + '&radar_rx_pin=' + encodeURIComponent(document.getElementById('hwRadarRx').value)
    + '&radar_tx_pin=' + encodeURIComponent(document.getElementById('hwRadarTx').value)
    + '&radar_baud=' + encodeURIComponent(document.getElementById('hwRadarBaud').value);

  showHwMsg(tr('Se valideaza si se salveaza...', 'Validating and saving...'), 'info');
  fetch('/api/hardware_config', {
    method: 'POST',
    headers: {'Content-Type': 'application/x-www-form-urlencoded'},
    body: body
  })
  .then(r => r.json().then(d => ({ok:r.ok, data:d})))
  .then(x => showHwMsg(
    x.ok ? tr('Configuratia a fost salvata. Dispozitivul reporneste.',
              'Configuration saved. The device is restarting.')
         : translateHardwareText(x.data.error || tr('Eroare', 'Error')),
    x.ok ? 'ok' : 'err'))
  .catch(function() {
    showHwMsg(tr('Conexiunea s-a inchis in timpul restartului.',
                 'The connection closed during restart.'), 'info');
  });
}

function resetHardware() {
  if (!confirm(tr('Restaurati pinii impliciti pentru profilul acestei placi?',
                  'Restore the default pins for this board profile?'))) return;
  fetch('/api/hardware_reset', {method:'POST'})
    .then(r => r.json())
    .then(d => showHwMsg(
      d.ok ? tr('Profilul implicit a fost restaurat. Dispozitivul reporneste.',
                'The default profile was restored. The device is restarting.')
           : tr('Resetarea configuratiei a esuat.', 'Failed to reset the configuration.'),
      d.ok ? 'ok' : 'err'))
    .catch(function() {
      showHwMsg(tr('Conexiunea s-a inchis in timpul restartului.',
                   'The connection closed during restart.'), 'info');
    });
}

function showHwMsg(txt, type) {
  var m = document.getElementById('hwMsg');
  m.textContent = txt;
  m.style.display = 'block';
  m.style.background = type === 'ok' ? '#d1fae5' : type === 'err' ? '#fee2e2' : '#dbeafe';
  m.style.color = type === 'ok' ? '#065f46' : type === 'err' ? '#991b1b' : '#1e40af';
}

// ---- Board Info ----
function setCapability(statusId, detailId, supported, detail) {
  var status = document.getElementById(statusId);
  status.textContent = supported ? tr('DA', 'YES') : tr('NU', 'NO');
  status.className = 'cap-status ' + (supported ? 'cap-yes' : 'cap-no');
  document.getElementById(detailId).textContent = detail;
}

function loadBoardInfo() {
  fetch('/api/board_info')
    .then(r => r.json())
    .then(d => {
      document.getElementById('biChipModel').textContent = d.chip_model || '-';
      document.getElementById('biBuildProfile').textContent = d.build_profile || '-';
      document.getElementById('biChipRev').textContent   = d.chip_revision;
      document.getElementById('biCores').textContent     = d.cpu_cores + ' x ' + d.cpu_freq + ' MHz';
      document.getElementById('biFreq').textContent      = d.cpu_freq + ' MHz';

      var zigbeeDetail;
      if (d.zigbee_external) {
        zigbeeDetail = tr('Coprocesor TLSR8258 disponibil prin UART intern. Mod firmware: ',
                          'TLSR8258 coprocessor available over internal UART. Firmware mode: ') +
          (d.zigbee_firmware_mode || tr('necunoscut', 'unknown')) + '.';
      } else if (d.zigbee_capable) {
        zigbeeDetail = tr('Radio IEEE 802.15.4 disponibil. Mod firmware: ',
                          'IEEE 802.15.4 radio available. Firmware mode: ') +
          (d.zigbee_firmware_mode || tr('necunoscut', 'unknown')) + '.';
      } else {
        zigbeeDetail = tr('Lipseste radioul IEEE 802.15.4 necesar pentru Zigbee nativ.',
                          'The IEEE 802.15.4 radio required for native Zigbee is not available.');
      }
      setCapability('biZigbeeStatus', 'biZigbeeDetail', d.zigbee_capable, zigbeeDetail);

      var threadDetail = d.thread_capable
        ? tr('Radio IEEE 802.15.4 disponibil pentru OpenThread si Matter over Thread.',
             'IEEE 802.15.4 radio available for OpenThread and Matter over Thread.')
        : tr('Thread nativ nu este disponibil fara radio IEEE 802.15.4.',
             'Native Thread is unavailable without an IEEE 802.15.4 radio.');
      setCapability('biThreadStatus', 'biThreadDetail', d.thread_capable, threadDetail);

      var matterTransports = [];
      if (d.matter_wifi_capable) matterTransports.push('WiFi');
      if (d.matter_thread_capable) matterTransports.push('Thread');
      var matterDetail = d.matter_capable
        ? tr('Transporturi hardware posibile: ', 'Available hardware transports: ') +
          matterTransports.join(' + ') + '.'
        : tr('Placa nu ofera un transport IP compatibil Matter in aceasta configuratie.',
             'The board does not provide a Matter-compatible IP transport in this configuration.');
      setCapability('biMatterStatus', 'biMatterDetail', d.matter_capable, matterDetail);
      document.getElementById('biCommunicationSummary').textContent =
        tr('Comunicare selectata: ', 'Selected communication: ') +
        communicationLabel(d.communication_selected) + ' | ' +
        tr('activa: ', 'active: ') + communicationLabel(d.communication_active);

      document.getElementById('biFlash').textContent     = (d.flash_size / 1048576).toFixed(1) + ' MB';
      document.getElementById('biPsram').textContent     =
        d.psram_size > 0 ? (d.psram_size / 1048576).toFixed(1) + ' MB' : tr('Nu', 'No');
      document.getElementById('biFreeHeap').textContent  = (d.free_heap / 1024).toFixed(1) + ' KB';
      document.getElementById('biMinHeap').textContent   = (d.min_free_heap / 1024).toFixed(1) + ' KB';
      document.getElementById('biSdk').textContent       = d.sdk_version || '-';
      document.getElementById('biMac').textContent       = d.mac_address || '-';
      document.getElementById('biUptime').textContent    = Math.floor(d.uptime_ms / 1000) + ' s';
      document.getElementById('biReset').textContent     = d.reset_reason || '-';
      document.getElementById('biSketchSize').textContent = (d.sketch_size / 1024).toFixed(1) + ' KB';
      document.getElementById('biSketchFree').textContent = (d.free_sketch_space / 1024).toFixed(1) + ' KB';
      document.getElementById('biMd5').textContent       = d.sketch_md5 || '-';
      document.getElementById('boardContent').style.display = 'block';
    })
    .catch(function() {
      alert(tr('Eroare la citirea informatiilor placii!',
               'Error reading board information!'));
    });
}

loadHardwareCfg();
loadUiLanguage();
</script>
</body>
</html>
)rawliteral";


#endif // WEBPAGES_H
