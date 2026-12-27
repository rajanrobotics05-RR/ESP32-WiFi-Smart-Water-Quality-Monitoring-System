
#include <WiFi.h>
#include <WebServer.h>
#include <OneWire.h>
#include <DallasTemperature.h>
#include <math.h>

// ---------------- Wi-Fi Access Point ----------------
const char* ssid = "Rajan_Robotics";
const char* password = "RR123456";

// ---------------- ESP32 Pins ----------------
#define TDS_PIN       34
#define PH_PIN        35
#define TEMP_PIN       4

// ---------------- DS18B20 ----------------
OneWire oneWire(TEMP_PIN);
DallasTemperature temperatureSensor(&oneWire);

bool temperatureAvailable = false;
float waterTemperature = 25.0;

// ---------------- ADC and Divider ----------------
// Both analog inputs use 10k / 10k voltage dividers.
// Reconstructed sensor voltage = ADC voltage * 2.
const float TDS_DIVIDER_RATIO = 2.0;
const float PH_DIVIDER_RATIO  = 2.0;

// ---------------- pH Calibration ----------------
// EXAMPLE VALUES ONLY.
// Replace with measured sensor-output voltages after
// calibrating with pH 7.00 and pH 4.00 buffer solutions.
// These are reconstructed voltages before the divider.
float PH7_VOLTAGE = 2.50;
float PH4_VOLTAGE = 2.90;

// ---------------- Demonstration Thresholds ----------------
const float TDS_WARNING_LIMIT = 500.0; // ppm estimate
const float PH_LOW_LIMIT = 6.5;
const float PH_HIGH_LIMIT = 8.5;

// ---------------- Sensor Readings ----------------
float tdsValue = 0.0;
float pHValue = 7.0;
float tdsVoltage = 0.0;
float pHVoltage = 0.0;

int tdsADC = 0;
int pHADC = 0;

bool warningActive = false;
bool sensorError = false;

// ---------------- Wi-Fi Web Server ----------------
WebServer server(80);

unsigned long lastReadTime = 0;
const unsigned long READ_INTERVAL = 2000;

// ---------------- Dashboard ----------------
const char webpage[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>Rajan Robotics Water Monitor</title>

<style>
body {
  margin:0;
  padding:15px;
  background:#101820;
  color:white;
  font-family:Arial,sans-serif;
  text-align:center;
}
.container {
  max-width:500px;
  margin:auto;
}
.header,.card {
  background:#1e2b38;
  padding:17px;
  margin:13px 0;
  border-radius:14px;
}
h2 {color:#ff4545;}
.grid {
  display:grid;
  grid-template-columns:1fr 1fr;
  gap:12px;
}
.value {
  font-size:29px;
  color:#42d9ff;
  font-weight:bold;
  margin:12px 0;
}
.unit {
  font-size:13px;
  color:#b8c8d8;
}
.status {
  background:#176b45;
  padding:13px;
  border-radius:9px;
  font-weight:bold;
}
.warning {
  background:#a52a2a;
}
.note {
  color:#f0c879;
  font-size:12px;
  line-height:1.5;
}
.footer {
  color:#aaa;
  font-size:13px;
  margin-top:20px;
}
@media(max-width:350px) {
  .grid {grid-template-columns:1fr;}
}
</style>
</head>

<body>
<div class="container">

<div class="header">
<h2>RAJAN ROBOTICS</h2>
<h3>Smart Water Quality Monitor</h3>
<p class="unit">ESP32 + TDS + pH + DS18B20</p>
</div>

<div class="grid">

<div class="card">
<h3>TDS</h3>
<div class="value" id="tds">--</div>
<div class="unit">ppm estimate</div>
</div>

<div class="card">
<h3>pH</h3>
<div class="value" id="ph">--</div>
<div class="unit">pH units</div>
</div>

<div class="card">
<h3>Water Temperature</h3>
<div class="value" id="temperature">--</div>
<div class="unit">°C</div>
</div>

<div class="card">
<h3>Sensor Status</h3>
<div class="value" id="tempStatus">--</div>
<div class="unit">DS18B20</div>
</div>

</div>

<div class="card">
<h3>Monitoring Status</h3>
<div class="status" id="status">Connecting...</div>
<p class="unit" id="updated">Waiting for readings</p>
</div>

<div class="card">
<h3>ADC Information</h3>
<p class="unit" id="adc">Waiting for readings</p>
</div>

<p class="note">
Educational monitoring prototype only.
These readings do not certify drinking-water safety.
</p>

<div class="footer">
Vision to Reality<br>
Rajan Robotics
</div>

</div>

<script>
async function updateData() {
  try {
    const response = await fetch('/data');

    if (!response.ok) throw new Error('Sensor unavailable');

    const d = await response.json();

    document.getElementById('tds').innerText =
      d.tds.toFixed(1);

    document.getElementById('ph').innerText =
      d.ph.toFixed(2);

    document.getElementById('temperature').innerText =
      d.temperature.toFixed(1);

    document.getElementById('tempStatus').innerText =
      d.temperatureAvailable ? 'OK' : 'MISSING';

    document.getElementById('adc').innerText =
      'TDS ADC: ' + d.tdsADC +
      ' | pH ADC: ' + d.phADC;

    const status = document.getElementById('status');

    if (d.warning) {
      status.innerText = 'WARNING – CHECK READINGS';
      status.className = 'status warning';
    } else {
      status.innerText = 'WITHIN DEMONSTRATION LIMITS';
      status.className = 'status';
    }

    document.getElementById('updated').innerText =
      'Updated: ' + new Date().toLocaleTimeString();

  } catch(error) {
    document.getElementById('status').innerText =
      'Sensor or connection error';
  }
}

updateData();
setInterval(updateData, 2000);
</script>
</body>
</html>
)rawliteral";

// ---------------- Average ADC Reading ----------------
int readAverageADC(int pin) {

  const int samples = 20;
  uint32_t total = 0;

  for (int i = 0; i < samples; i++) {
    total += analogRead(pin);
    delay(3);
  }

  return total / samples;
}

// ---------------- Read Water Temperature ----------------
void readTemperature() {

  temperatureSensor.requestTemperatures();

  float t = temperatureSensor.getTempCByIndex(0);

  if (t != DEVICE_DISCONNECTED_C &&
      !isnan(t) &&
      t >= -10.0 &&
      t <= 85.0) {

    waterTemperature = t;
    temperatureAvailable = true;

  } else {

    // Fallback for TDS calculation only.
    waterTemperature = 25.0;
    temperatureAvailable = false;
  }
}

// ---------------- Read TDS and pH ----------------
void readSensors() {

  tdsADC = readAverageADC(TDS_PIN);
  pHADC = readAverageADC(PH_PIN);

  // Convert ADC pin voltage to sensor output voltage.
  float tdsPinVoltage =
    analogReadMilliVolts(TDS_PIN) / 1000.0;

  float phPinVoltage =
    analogReadMilliVolts(PH_PIN) / 1000.0;

  tdsVoltage = tdsPinVoltage * TDS_DIVIDER_RATIO;
  pHVoltage = phPinVoltage * PH_DIVIDER_RATIO;

  readTemperature();

  // -------- TDS temperature compensation --------
  float compensationCoefficient =
    1.0 + 0.02 * (waterTemperature - 25.0);

  float compensationVoltage =
    tdsVoltage / compensationCoefficient;

  // Approximate TDS conversion.
  // Must be calibrated for the actual TDS sensor.
  tdsValue =
    (133.42 * compensationVoltage *
     compensationVoltage * compensationVoltage
     - 255.86 * compensationVoltage *
     compensationVoltage
     + 857.39 * compensationVoltage) * 0.5;

  if (tdsValue < 0) tdsValue = 0;

  // -------- Two-point pH calibration --------
  float voltageDifference = PH4_VOLTAGE - PH7_VOLTAGE;

  if (fabs(voltageDifference) > 0.001) {

    pHValue = 7.0 +
      (pHVoltage - PH7_VOLTAGE) *
      (4.0 - 7.0) / voltageDifference;

  } else {

    pHValue = NAN;
  }

  // -------- Demonstration warning --------
  warningActive =
    (tdsValue > TDS_WARNING_LIMIT) ||
    (!isnan(pHValue) &&
      (pHValue < PH_LOW_LIMIT || pHValue > PH_HIGH_LIMIT));

  sensorError = isnan(pHValue);

  Serial.println("--------------------------");

  Serial.print("TDS ADC: ");
  Serial.println(tdsADC);

  Serial.print("TDS voltage: ");
  Serial.println(tdsVoltage, 3);

  Serial.print("TDS estimate: ");
  Serial.print(tdsValue, 1);
  Serial.println(" ppm");

  Serial.print("pH ADC: ");
  Serial.println(pHADC);

  Serial.print("pH voltage: ");
  Serial.println(pHVoltage, 3);

  Serial.print("pH: ");
  Serial.println(pHValue, 2);

  Serial.print("Temperature: ");
  Serial.print(waterTemperature, 1);
  Serial.println(" C");

  Serial.print("DS18B20 available: ");
  Serial.println(temperatureAvailable ? "YES" : "NO");

  Serial.print("Warning: ");
  Serial.println(warningActive ? "YES" : "NO");
}

// ---------------- Dashboard ----------------
void handleRoot() {
  server.send_P(200, "text/html", webpage);
}

// ---------------- Sensor Data API ----------------
void handleData() {

  String json = "{";

  json += "\"tds\":";
  json += String(tdsValue, 2);

  json += ",\"ph\":";
  json += isnan(pHValue) ? "0" : String(pHValue, 2);

  json += ",\"temperature\":";
  json += String(waterTemperature, 2);

  json += ",\"temperatureAvailable\":";
  json += temperatureAvailable ? "true" : "false";

  json += ",\"tdsADC\":";
  json += String(tdsADC);

  json += ",\"phADC\":";
  json += String(pHADC);

  json += ",\"warning\":";
  json += (warningActive || sensorError) ? "true" : "false";

  json += "}";

  server.send(200, "application/json", json);
}

// ---------------- Setup ----------------
void setup() {

  Serial.begin(115200);
  delay(1000);

  Serial.println();
  Serial.println("RAJAN ROBOTICS");
  Serial.println("ESP32 Wi-Fi Smart Water Quality Monitor");

  analogReadResolution(12);
  analogSetPinAttenuation(TDS_PIN, ADC_11db);
  analogSetPinAttenuation(PH_PIN, ADC_11db);

  temperatureSensor.begin();
  temperatureSensor.setResolution(11);

  // Start Wi-Fi Access Point
  WiFi.mode(WIFI_AP);
  WiFi.softAP(ssid, password);

  Serial.println();
  Serial.println("Wi-Fi Access Point Started");

  Serial.print("SSID: ");
  Serial.println(ssid);

  Serial.print("Dashboard: http://");
  Serial.println(WiFi.softAPIP());

  // Initial sensor readings
  readSensors();

  // Start web server
  server.on("/", handleRoot);
  server.on("/data", handleData);

  server.begin();

  Serial.println("Web server started");
}

// ---------------- Main Loop ----------------
void loop() {

  server.handleClient();

  if (millis() - lastReadTime >= READ_INTERVAL) {

    lastReadTime = millis();
    readSensors();
  }
}
