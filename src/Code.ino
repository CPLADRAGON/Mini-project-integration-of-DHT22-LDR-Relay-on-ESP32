#include "DHT.h"

//DHT Sensor Setup (Temperature/Humidity)
#define DHTPIN 14   
#define DHTTYPE DHT22 
DHT dht(DHTPIN, DHTTYPE);

//Light Sensor Setup (Analog/Digital)
const int AO_PIN = 1;  // ADC-capable pin (Light Sensor Analog Out)
const int DO_PIN = 18;  // Digital pin (Light Sensor Digital Out)
const bool DO_ACTIVE_LOW = true; 

// ADC Calibration Parameters (35 was measured when phone torch light shines on LDR, 4095 was measured when LDR was covered)
const float A_TORCH = 35.0f; 
const float A_DARK = 4095.0f; 

//Relay Control Setup
const int RELAY_PIN = 2; // Relay control pin
const float BRIGHTNESS_THRESHOLD = 80.0f; // Threshold for switching the LED (90% or higher means TORCH is ON)

//Timing Control
const long DHT_INTERVAL_MS = 5000;
unsigned long lastDHTReadTime = 0;

// Variables to hold the last valid temperature and humidity data
float last_h = NAN;
float last_t = NAN;


//Light Sensor Averaging Function
uint16_t readAvg(int pin, int n = 10) {
 uint32_t acc = 0;
 for (int i = 0; i < n; i++) { acc += analogRead(pin); }
 return acc / n;
}

//Function to handle all DHT reading logic
void readAndPrintDHT(bool force_print = false) {
  float h = dht.readHumidity();
  float t = dht.readTemperature(); // Celsius
  
  // Check if any reads failed
  if (isnan(h) || isnan(t)) {
   // If failed, use the last valid reading for on-demand requests
      if (force_print) {
        Serial.println(F("DHT Read Failed. Using last known data..."));
        h = last_h;
        t = last_t;
      } else {
        Serial.println(F("DHT Failed to read! Check wiring and 10k pull-up resistor."));
        return;
      }
  }

    // If successful, update the last valid readings
    if (!isnan(h)) last_h = h;
    if (!isnan(t)) last_t = t;
    
    float f = dht.readTemperature(true); // Fahrenheit
    float hif = dht.computeHeatIndex(f, h);
    float hic = dht.computeHeatIndex(t, h, false);

  Serial.println(F("------------------- DHT READ -------------------"));
    
    Serial.print(F("Humidity: ")); Serial.print(h); Serial.print(F("% "));
    Serial.print(F("Temp: ")); Serial.print(t); Serial.print(F("°C / "));
    Serial.print(f); Serial.print(F("°F "));
    Serial.print(F("Heat Index: ")); Serial.print(hic); Serial.println(F("°C"));
}


void setup() {
 Serial.begin(115200); 
 Serial.println(F("--- Integrated Sensor Test (DHT22 & Light Sensor) ---"));

 // Light Sensor Pin Setup
 pinMode(AO_PIN, INPUT);
 pinMode(DO_PIN, INPUT); 

 // ADC Setup
 analogReadResolution(12);    
 analogSetPinAttenuation(AO_PIN, ADC_11db);

 // DHT Sensor Setup
 dht.begin();
 
 // RELAY PIN SETUP
 pinMode(RELAY_PIN, OUTPUT);
 // Ensure relay starts in a safe state (LED OFF)
 digitalWrite(RELAY_PIN, HIGH); // Assuming active-low, HIGH means OFF

 // Wait for first reading to stabilize
  readAndPrintDHT(true); 
 Serial.println(F("Sensors initialized. Waiting 5s for next automatic DHT reading..."));
}


void loop() {
 unsigned long current_time = millis();

  // -----------------------------------------------------------------
  // a. Handle Serial Input (On-Demand Temperature)
  // -----------------------------------------------------------------
  if (Serial.available()) {
    String command = Serial.readStringUntil('\n');
    command.trim(); // Remove whitespace and newline

    if (command.equalsIgnoreCase("T") || command.equalsIgnoreCase("TEMP")) {
      Serial.println(F("\n--- Serial Request: Temperature ---"));
      // Immediately read and print DHT data, bypassing the 5-second timer
      readAndPrintDHT(true); 
      Serial.println(F("-----------------------------------"));
    }
  }

  // -----------------------------------------------------------------
 // b. DHT Sensor Reading (Runs every 5000ms)
  // -----------------------------------------------------------------
 if (current_time - lastDHTReadTime >= DHT_INTERVAL_MS) {
  lastDHTReadTime = current_time; // Reset timer
  readAndPrintDHT(); // Calls the function to handle DHT reading
 }

  // -----------------------------------------------------------------
 // c. Light Sensor & Relay Control (Runs on every loop iteration)
  // -----------------------------------------------------------------
 unsigned long start_time_us = micros(); 

 //Analog brightness
 uint16_t raw = readAvg(AO_PIN); 

 //Calibrated brightness calculation
 float percent_unclamped = 100.0f * (A_DARK - raw) / (A_DARK - A_TORCH);
 float percent = constrain(percent_unclamped, 0.0f, 100.0f);
 
 //Digital threshold (DO)
 int doVal = digitalRead(DO_PIN);
 bool thresholdMet = DO_ACTIVE_LOW ? (doVal == LOW) : (doVal == HIGH);

 // RELAY CONTROL LOGIC
 int relayState; 
 String ledStatus; 

 if (percent < BRIGHTNESS_THRESHOLD) {
  // Light is dim (Room Light) -> Red LED ON
  relayState = LOW; // Active-LOW relay ON
  ledStatus = "LED ON (Room Light)";
 } else {
  // Light is bright (Phone Torch Light) -> Red LED OFF
  relayState = HIGH; // Active-LOW relay OFF
  ledStatus = "LED OFF (Torch Light)";
   //Print Light Sensor Data, only print when LED is off to prevent readings spamming serial monitor
  Serial.print("Light AO raw: "); Serial.print(raw);
  Serial.print(" Brightness: "); Serial.print(percent, 1); Serial.print("%");
  Serial.print(" DO: "); Serial.print(doVal ? "HIGH" : "LOW");
  Serial.print(" -> OUT: "); Serial.print(thresholdMet ? "ON" : "OFF");
  Serial.print(" | RELAY: "); Serial.println(ledStatus); 
 }

 digitalWrite(RELAY_PIN, relayState); 

}