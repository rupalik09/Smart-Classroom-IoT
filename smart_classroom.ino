/*
  Smart Classroom Automation System - ESP32
  -----------------------------------------
  Pin connections:
    PIR (HC-SR501) OUT  -> GPIO 27   (VCC -> VIN/5V, GND -> GND)
    LDR module AO       -> GPIO 34   (VCC -> 3V3,    GND -> GND)
    DHT11 DATA          -> GPIO 4    (VCC -> 3V3,    GND -> GND)
    LED (+) via 220 ohm -> GPIO 26   (LED cathode -> GND)
    Fan / DC motor ctrl -> GPIO 25   (via NPN transistor base through 1k, or relay IN)

  Libraries (Arduino IDE > Library Manager):
    - "DHT sensor library" by Adafruit
    - "Adafruit Unified Sensor"
  Board: "ESP32 Dev Module"
*/

#include <DHT.h>

// ---------- Pin definitions ----------
#define PIR_PIN   27
#define LDR_PIN   33
#define DHT_PIN   4
#define LED_PIN   26
#define FAN_PIN   25

#define DHTTYPE   DHT11

// ---------- Tunable settings ----------
const int  LDR_DARK_THRESHOLD = 2000;   // ADC 0-4095. Calibrate: see Serial Monitor.
const bool LDR_DARK_IS_HIGH   = true;   // true: module AO reads HIGHER in darkness.
                                        // Set false if your module reads LOWER in darkness.
const float TEMP_THRESHOLD    = 30.0;   // deg C: fan turns ON above this
const float TEMP_HYSTERESIS   = 1.0;    // fan turns OFF below (threshold - hysteresis)
const unsigned long OCCUPANCY_TIMEOUT = 30000;  // ms room stays "occupied" after last motion
const unsigned long DHT_INTERVAL      = 2000;   // ms between DHT11 reads (min ~1000)

// Set to true if you use an active-LOW relay module for the fan instead of a transistor
const bool FAN_ACTIVE_LOW = false;

// ---------- State ----------
DHT dht(DHT_PIN, DHTTYPE);

unsigned long lastMotionTime = 0;
unsigned long lastDhtRead    = 0;
float temperature = NAN;
float humidity    = NAN;
bool  fanOn       = false;

void setFan(bool on) {
  fanOn = on;
  digitalWrite(FAN_PIN, (on != FAN_ACTIVE_LOW) ? HIGH : LOW);
}

void setup() {
  Serial.begin(115200);

  pinMode(PIR_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);
  pinMode(FAN_PIN, OUTPUT);
  analogReadResolution(12);

  setFan(false);
  digitalWrite(LED_PIN, LOW);

  dht.begin();

  Serial.println("PIR warming up (~30-60 s)...");
  delay(30000);   // HC-SR501 needs warm-up time; reduce while testing if needed
  Serial.println("System ready.");
}

void loop() {
  unsigned long now = millis();

  // ---- 1. Occupancy (PIR) ----
  if (digitalRead(PIR_PIN) == HIGH) {
    lastMotionTime = now;
  }
  bool occupied = (lastMotionTime != 0) && (now - lastMotionTime < OCCUPANCY_TIMEOUT);

  // ---- 2. Ambient light (LDR) ----
  int ldrValue = analogRead(LDR_PIN);
  bool isDark = LDR_DARK_IS_HIGH ? (ldrValue > LDR_DARK_THRESHOLD)
                                 : (ldrValue < LDR_DARK_THRESHOLD);

  // ---- 3. Temperature (DHT11) ----
  if (now - lastDhtRead >= DHT_INTERVAL) {
    lastDhtRead = now;
    float t = dht.readTemperature();
    float h = dht.readHumidity();
    if (!isnan(t) && !isnan(h)) {
      temperature = t;
      humidity    = h;
    } else {
      Serial.println("DHT11 read failed - check wiring");
    }
  }

  // ---- 4. Control logic ----
  // Light: ON only when someone is present AND the room is dark
  bool lightOn = occupied && isDark;
  digitalWrite(LED_PIN, lightOn ? HIGH : LOW);

  // Fan: ON only when occupied AND hot (with hysteresis to avoid rapid toggling)
  if (!occupied) {
    if (fanOn) setFan(false);
  } else if (!isnan(temperature)) {
    if (!fanOn && temperature >= TEMP_THRESHOLD) {
      setFan(true);
    } else if (fanOn && temperature <= (TEMP_THRESHOLD - TEMP_HYSTERESIS)) {
      setFan(false);
    }
  }

  // ---- 5. Debug output ----
  static unsigned long lastPrint = 0;
  if (now - lastPrint >= 1000) {
    lastPrint = now;
    Serial.printf("Occupied:%d | LDR:%d (%s) | Temp:%.1fC Hum:%.0f%% | Light:%s | Fan:%s\n",
                  occupied, ldrValue, isDark ? "dark" : "bright",
                  temperature, humidity,
                  lightOn ? "ON" : "OFF", fanOn ? "ON" : "OFF");
  }

  delay(50);
}
