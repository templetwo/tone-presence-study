#include <Wire.h>
#include "paj7620.h"
#include <Arduino_HTS221.h>
#include <Arduino_LPS22HB.h>
#include <Adafruit_NeoPixel.h>

// -------------------- PIN DEFINITIONS --------------------
const int speakerPin = 9;
const int vibrationSensorPin = 2;
const int magneticSensorPin  = 3;

// -------------------- LED RING --------------------
Adafruit_NeoPixel strip(12, 6, NEO_GRB + NEO_KHZ800);

// -------------------- STATE MACHINE --------------------
enum SystemState {
  STATE_IDLE,
  STATE_BASELINE,
  STATE_ENCODING,
  STATE_REST
};

SystemState currentState = STATE_IDLE;

// -------------------- FREQUENCY SETTINGS --------------------
int currentFrequency = 200;

// ----------------------------------------------------------
//                    SETUP
// ----------------------------------------------------------
void setup() {
  Serial.begin(115200);
  while (!Serial);
  Serial.println("Cymatics Resonance Experiment v2.0 Initializing...");

  // Speaker
  pinMode(speakerPin, OUTPUT);
  Serial.println("Speaker pin initialized.");

  // LED Ring
  strip.begin();
  strip.show();
  strip.setBrightness(50);
  Serial.println("LED Ring initialized.");

  // External Sensors
  pinMode(vibrationSensorPin, INPUT);
  pinMode(magneticSensorPin, INPUT);
  Serial.println("External sensors initialized.");

  // Gesture Sensor
  Wire.begin();
  paj7620Init();
  Serial.println("Gesture Sensor initialized.");

  // Onboard Sensors
  bool htsOK = HTS.begin();
  bool baroOK = BARO.begin();

  if (!htsOK || !baroOK) {
    Serial.println("⚠ Warning: Failed to initialize one or more onboard sensors.");
    if (!htsOK) Serial.println("  - HTS221 (temp/humidity) missing.");
    if (!baroOK) Serial.println("  - LPS22HB (pressure) missing.");
  } else {
    Serial.println("Onboard sensors initialized.");
  }

  Serial.println("\nInitialization Complete. System is IDLE.");
  Serial.println("Send 'b' (baseline), 'e' (encoding), 'r' (rest), 's' (stop).");
}

// ----------------------------------------------------------
//                    MAIN LOOP
// ----------------------------------------------------------
void loop() {

  // Look for commands from the serial monitor
  if (Serial.available() > 0) {
    char command = Serial.read();
    handleCommand(command);
  }

  switch (currentState) {
    case STATE_IDLE:
      runIdle();
      break;
    case STATE_BASELINE:
      runBaseline();
      break;
    case STATE_ENCODING:
      runEncoding();
      break;
    case STATE_REST:
      runRest();
      break;
  }

  delay(100);
}

// ----------------------------------------------------------
//                STATE MACHINE FUNCTIONS
// ----------------------------------------------------------

void runIdle() {
  // No frequency, LED soft breathing
  strip.fill(strip.Color(0, 0, 10));  
  strip.show();
}

void runBaseline() {
  playFrequency(200);
  setLedColor(0, 0, 255);

  logAllSensorData("BASELINE");
}

void runEncoding() {
  playFrequency(currentFrequency);
  setLedColor(255, 100, 0);

  logAllSensorData("ENCODING");
}

void runRest() {
  playFrequency(0);
  setLedColor(0, 255, 50);

  logAllSensorData("REST");
}

// ----------------------------------------------------------
//                 COMMAND HANDLING
// ----------------------------------------------------------
void handleCommand(char command) {
  if (command == 'b') {
    currentState = STATE_BASELINE;
    Serial.println("Switched to BASELINE.");
  }
  else if (command == 'e') {
    currentState = STATE_ENCODING;
    Serial.println("Switched to ENCODING.");
  }
  else if (command == 'r') {
    currentState = STATE_REST;
    Serial.println("Switched to REST.");
  }
  else if (command == 's') {
    currentState = STATE_IDLE;
    Serial.println("System IDLE.");
  }
}

// ----------------------------------------------------------
//                    FREQUENCY OUTPUT
// ----------------------------------------------------------
void playFrequency(int freq) {
  if (freq == 0) {
    noTone(speakerPin);
    return;
  }
  tone(speakerPin, freq);
}

// ----------------------------------------------------------
//                    LED COLOR HELPERS
// ----------------------------------------------------------
void setLedColor(int r, int g, int b) {
  strip.fill(strip.Color(r, g, b));
  strip.show();
}

// ----------------------------------------------------------
//                    SENSOR LOGGING
// ----------------------------------------------------------
void logAllSensorData(String state) {
  
  float temp = HTS.readTemperature();
  float hum  = HTS.readHumidity();
  float pres = BARO.readPressure();

  int vib = digitalRead(vibrationSensorPin);
  int mag = digitalRead(magneticSensorPin);

  uint8_t gestureData = 0;
  paj7620ReadReg(0x43, 1, &gestureData);
  int gesture = gestureData;

  Serial.print(millis());
  Serial.print(",");
  Serial.print(state);
  Serial.print(",");
  Serial.print(currentFrequency);
  Serial.print(",");
  Serial.print(temp);
  Serial.print(",");
  Serial.print(hum);
  Serial.print(",");
  Serial.print(pres);
  Serial.print(",");
  Serial.print(vib);
  Serial.print(",");
  Serial.print(mag);
  Serial.print(",");
  Serial.println(gesture);
}