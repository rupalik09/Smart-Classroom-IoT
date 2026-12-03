
#include <WiFi.h>
#include <WebServer.h>
#include <DHT.h>

// ---------- WIFI SETTINGS ----------
const char* ssid = "Rupali";
const char* password = "rutu123456789";

// ---------- SENSOR PINS ----------
#define DHT_PIN 25
#define DHT_TYPE DHT11
#define LED_PIN 33
#define LDR_DO_PIN 27
#define PIR_PIN 26
// For many LDR comparator modules, DO is LOW in bright light.
// This setting assumes DO = HIGH in darkness and DO = LOW in brightness.
#define DARK_STATE HIGH

DHT dht(DHT_PIN, DHT_TYPE);
WebServer server(80);

// ---------- DASHBOARD HTML ----------
const char dashboard[] PROGMEM = R"HTML(
<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>Smart Classroom</title>

<style>
* { box-sizing: border-box; }

body {
  margin: 0;
  font-family: Arial, sans-serif;
  background: linear-gradient(135deg, #101827, #182b46);
  color: #f8fafc;
  min-height: 100vh;
}

header {
  text-align: center;
  padding: 30px 15px 22px;
}

header .school-icon {
  font-size: 48px;
}

header h1 {
  margin: 10px 0 8px;
  font-size: clamp(26px, 5vw, 38px);
}

header p {
  margin: 0;
  color: #b9c8dc;
}

.connection {
  display: inline-flex;
  align-items: center;
  gap: 8px;
  margin-top: 16px;
  padding: 8px 14px;
  background: #193b37;
  color: #86efac;
  border-radius: 25px;
  font-size: 13px;
}

.dot {
  width: 9px;
  height: 9px;
  border-radius: 50%;
  background: #4ade80;
  box-shadow: 0 0 10px #4ade80;
}

main {
  max-width: 1050px;
  padding: 0 18px 30px;
  margin: auto;
}

.section-title {
  color: #d8e5f7;
  font-size: 18px;
  margin: 14px 0;
}

.grid {
  display: grid;
  grid-template-columns: repeat(auto-fit, minmax(230px, 1fr));
  gap: 17px;
}

.card {
  position: relative;
  overflow: hidden;
  background: rgba(255,255,255,0.07);
  border: 1px solid rgba(255,255,255,0.12);
  border-radius: 20px;
  padding: 21px;
  box-shadow: 0 12px 28px rgba(0,0,0,0.15);
  transition: transform .2s, border-color .2s;
}

.card:hover {
  transform: translateY(-3px);
  border-color: rgba(255,255,255,0.3);
}

.card-top {
  display: flex;
  align-items: center;
  gap: 14px;
}

.icon {
  width: 62px;
  height: 62px;
  flex-shrink: 0;
  display: grid;
  place-items: center;
  font-size: 34px;
  border-radius: 17px;
  background: rgba(255,255,255,0.09);
}

.temp-icon { background: #713c3b; }
.humidity-icon { background: #164e79; }
.light-icon { background: #66501b; }
.led-icon { background: #4c3b76; }
.motion-icon { background: #165b50; }

.label {
  color: #b9c8dc;
  font-size: 14px;
  margin-bottom: 7px;
}

.value {
  font-size: 30px;
  font-weight: 700;
  letter-spacing: -1px;
}

.unit {
  font-size: 15px;
  color: #c2d0e1;
  font-weight: normal;
}

.description {
  color: #b9c8dc;
  font-size: 13px;
  margin-top: 17px;
}

.status-pill {
  display: inline-block;
  margin-top: 15px;
  padding: 7px 12px;
  border-radius: 20px;
  background: #29384c;
  color: #e2e8f0;
  font-size: 13px;
  font-weight: bold;
}

.good {
  background: #14532d;
  color: #bbf7d0;
}

.warning {
  background: #713f12;
  color: #fde68a;
}

.bad {
  background: #7f1d1d;
  color: #fecaca;
}

.bulb {
  transition: filter .3s, opacity .3s;
}

.bulb.on {
  filter: drop-shadow(0 0 12px #facc15);
}

.bulb.off {
  filter: grayscale(1);
  opacity: .45;
}

.footer {
  text-align: center;
  color: #9fb0c7;
  font-size: 13px;
  padding: 24px 10px;
}

#updated { color: #86efac; }

@media (max-width: 500px) {
  header { padding-top: 24px; }
  .grid { grid-template-columns: 1fr; }
  .card { padding: 18px; }
}
</style>
</head>

<body>
<header>
  <div class="school-icon">🏫</div>
  <h1>Smart Classroom</h1>
  <p>IoT Environment Monitoring System</p>
  <div class="connection">
    <span class="dot" id="connectionDot"></span>
    <span id="connectionText">Connecting to ESP32...</span>
  </div>
</header>

<main>
  <div class="section-title">📊 Classroom Overview</div>

  <div class="grid">

    <!-- TEMPERATURE -->
    <div class="card">
      <div class="card-top">
        <div class="icon temp-icon">🌡️</div>
        <div>
          <div class="label">Temperature</div>
          <div class="value">
            <span id="temp">--</span><span class="unit"> °C</span>
          </div>
        </div>
      </div>
      <div class="description">Current classroom temperature</div>
      <div class="status-pill" id="tempStatus">Waiting for data</div>
    </div>

    <!-- HUMIDITY -->
    <div class="card">
      <div class="card-top">
        <div class="icon humidity-icon">💧</div>
        <div>
          <div class="label">Humidity</div>
          <div class="value">
            <span id="humidity">--</span><span class="unit"> %</span>
          </div>
        </div>
      </div>
      <div class="description">Moisture level in classroom air</div>
      <div class="status-pill" id="humidityStatus">Waiting for data</div>
    </div>

    <!-- LDR -->
    <div class="card">
      <div class="card-top">
        <div class="icon light-icon" id="lightIcon">🌙</div>
        <div>
          <div class="label">Light Sensor (LDR)</div>
          <div class="value" id="light">--</div>
        </div>
      </div>
      <div class="description">Ambient light threshold status</div>
      <div class="status-pill" id="lightStatus">Waiting for data</div>
    </div>

    <!-- LED -->
    <div class="card">
      <div class="card-top">
        <div class="icon led-icon">
          <span class="bulb off" id="bulb">💡</span>
        </div>
        <div>
          <div class="label">Classroom LED</div>
          <div class="value" id="led">--</div>
        </div>
      </div>
      <div class="description">Automatic lighting control</div>
      <div class="status-pill" id="ledStatus">Waiting for data</div>
    </div>

    <!-- PIR MOTION -->
    <div class="card">
      <div class="card-top">
        <div class="icon motion-icon" id="motionIcon">🚶</div>
        <div>
          <div class="label">PIR Motion Sensor</div>
          <div class="value" id="motion">--</div>
        </div>
      </div>
      <div class="description">Movement detected in the room</div>
      <div class="status-pill" id="motionStatus">Waiting for data</div>
    </div>

  </div>

  <div class="footer">
    <div>ESP32 Live Monitoring Dashboard</div>
    <p id="updated">Waiting for sensor readings...</p>
    <div>Auto-refreshes every 2 seconds</div>
  </div>
</main>

<script>
function setStatus(id, text, type) {
  const el = document.getElementById(id);
  el.textContent = text;
  el.className = 'status-pill ' + (type || '');
}

async function updateDashboard() {
  try {
    const response = await fetch('/data', { cache: 'no-store' });
    if (!response.ok) throw new Error('Server error');

    const d = await response.json();

    document.getElementById('connectionText').textContent =
      'ESP32 Connected';
    document.getElementById('connectionDot').style.background = '#4ade80';
    document.getElementById('connectionDot').style.boxShadow =
      '0 0 10px #4ade80';

    // Temperature
    document.getElementById('temp').textContent =
      d.temperature === null ? '--' : d.temperature;

    if (d.temperature === null) {
      setStatus('tempStatus', 'Sensor read error', 'bad');
    } else {
      setStatus('tempStatus', 'Live reading', 'good');
    }

    // Humidity
    document.getElementById('humidity').textContent =
      d.humidity === null ? '--' : d.humidity;

    if (d.humidity === null) {
      setStatus('humidityStatus', 'Sensor read error', 'bad');
    } else {
      setStatus('humidityStatus', 'Live reading', 'good');
    }

    // Light
    document.getElementById('light').textContent = d.light;
    document.getElementById('lightIcon').textContent =
      d.light === 'DARK' ? '🌙' : '☀️';

    setStatus(
      'lightStatus',
      d.light === 'DARK' ? '🌙 Low light detected' : '☀️ Bright detected',
      d.light === 'DARK' ? 'warning' : 'good'
    );

    // LED
    document.getElementById('led').textContent = d.led;
    const bulb = document.getElementById('bulb');
    bulb.className = d.led === 'ON' ? 'bulb on' : 'bulb off';

    setStatus(
      'ledStatus',
      d.led === 'ON' ? '🟡 Light is ON' : '⚫ Light is OFF',
      d.led === 'ON' ? 'good' : ''
    );

    // Motion
    document.getElementById('motion').textContent =
      d.motion === 'MOTION DETECTED' ? 'Detected' : 'None';

    document.getElementById('motionIcon').textContent =
      d.motion === 'MOTION DETECTED' ? '🏃' : '🚶';

    setStatus(
      'motionStatus',
      d.motion === 'MOTION DETECTED'
        ? '🚶 Movement detected'
        : 'No movement detected',
      d.motion === 'MOTION DETECTED' ? 'warning' : 'good'
    );

    document.getElementById('updated').textContent =
      'Last updated: ' + new Date().toLocaleTimeString();

  } catch (error) {
    document.getElementById('connectionText').textContent =
      'ESP32 Disconnected';
    document.getElementById('connectionDot').style.background = '#f87171';
    document.getElementById('connectionDot').style.boxShadow =
      '0 0 10px #f87171';
    document.getElementById('updated').textContent =
      'Cannot reach ESP32. Retrying...';
  }
}

updateDashboard();
setInterval(updateDashboard, 2000);
</script>
</body>
</html>
)HTML";

// ---------- DASHBOARD ROUTE ----------
void handleRoot() {
  server.send_P(200, "text/html", dashboard);
}

// ---------- SENSOR DATA ROUTE ----------
void handleData() {
  int ldrState = digitalRead(LDR_DO_PIN);
  int pirState = digitalRead(PIR_PIN);

  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();

  bool isDark = (ldrState == DARK_STATE);

  String json = "{";

  json += "\"temperature\":";
  json += isnan(temperature) ? "null" : String(temperature, 1);

  json += ",\"humidity\":";
  json += isnan(humidity) ? "null" : String(humidity, 1);

  json += ",\"light\":\"";
  json += isDark ? "DARK" : "BRIGHT";

  json += "\",\"led\":\"";
  json += isDark ? "ON" : "OFF";

  json += "\",\"motion\":\"";
  json += pirState == HIGH ? "MOTION DETECTED" : "NO MOTION";

  json += "\"}";

  server.sendHeader("Cache-Control", "no-store");
  server.send(200, "application/json", json);
}

// ---------- SETUP ----------
void setup() {
  Serial.begin(115200);

  pinMode(LDR_DO_PIN, INPUT);
  pinMode(PIR_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);

  digitalWrite(LED_PIN, LOW);
  dht.begin();

  WiFi.begin(ssid, password);
  Serial.print("Connecting to Wi-Fi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWi-Fi connected!");
  Serial.print("Dashboard IP address: http://");
  Serial.println(WiFi.localIP());

  server.on("/", handleRoot);
  server.on("/data", handleData);
  server.begin();

  Serial.println("Dashboard server started!");
}

// ---------- MAIN LOOP ----------
void loop() {
  const int ldrState = digitalRead(LDR_DO_PIN);
  const bool isDark = (ldrState == DARK_STATE);

  // One place controls the physical LED: ON only when the LDR says DARK.
  digitalWrite(LED_PIN, isDark ? HIGH : LOW);

  // Debug output: check this in Serial Monitor at 115200 baud.
  static unsigned long lastPrint = 0;
  if (millis() - lastPrint >= 1000) {
    lastPrint = millis();
    Serial.print("LDR DO = ");
    Serial.print(ldrState);
    Serial.print(" | Status = ");
    Serial.print(isDark ? "DARK" : "BRIGHT");
    Serial.print(" | LED = ");
    Serial.println(isDark ? "ON" : "OFF");
  }

  server.handleClient();
}
