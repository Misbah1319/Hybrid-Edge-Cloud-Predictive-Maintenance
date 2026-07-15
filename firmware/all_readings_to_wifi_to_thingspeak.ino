/*********************************************************
 * ESP32 + DHT22 + ADXL345 + L298N + ThingSpeak
 *
 * Functions:
 * 1. Connect ESP32 to Wi-Fi
 * 2. Read Temperature & Humidity from DHT22
 * 3. Read X, Y, Z Acceleration from ADXL345
 * 4. Calculate Total Vibration
 * 5. Run DC Motor Continuously
 * 6. Upload Sensor Data to ThingSpeak
 * 7. Display Data on Serial Monitor
 *********************************************************/

#include <WiFi.h>
#include "ThingSpeak.h"

#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_ADXL345_U.h>
#include <DHT.h>

// =====================================================
// WiFi Credentials
// =====================================================

const char* ssid = "Redmi Note 13 5G";
const char* password = "misba1234";

// =====================================================
// ThingSpeak Configuration
// =====================================================

unsigned long channelID = 3409328;
const char* writeAPIKey = "CNHTBE2Y0A4CTYAB";

WiFiClient client;

// =====================================================
// DHT22 Configuration
// =====================================================

#define DHTPIN 15
#define DHTTYPE DHT22

DHT dht(DHTPIN, DHTTYPE);

// =====================================================
// ADXL345 Configuration
// =====================================================

Adafruit_ADXL345_Unified accel =
Adafruit_ADXL345_Unified(12345);

// =====================================================
// Motor Driver Pins (L298N)
// =====================================================

#define IN3 26
#define IN4 27

// =====================================================
// Setup
// =====================================================

void setup()
{
  Serial.begin(115200);

  Serial.println();
  Serial.println("================================");
  Serial.println("SYSTEM STARTING...");
  Serial.println("================================");

  // -------------------------------------------------
  // Initialize DHT22
  // -------------------------------------------------

  dht.begin();

  // -------------------------------------------------
  // Initialize ADXL345
  // -------------------------------------------------

  if (!accel.begin())
  {
    Serial.println("ADXL345 NOT DETECTED!");
    while (1);
  }

  // -------------------------------------------------
  // Configure Motor Driver Pins
  // -------------------------------------------------

  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  // -------------------------------------------------
  // Start Motor
  // -------------------------------------------------

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);

  Serial.println("Motor Started");

  // -------------------------------------------------
  // Connect WiFi
  // -------------------------------------------------

  Serial.print("Connecting to WiFi");

  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED)
  {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("WiFi Connected!");

  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());

  // -------------------------------------------------
  // Start ThingSpeak
  // -------------------------------------------------

  ThingSpeak.begin(client);

  Serial.println("ThingSpeak Ready");

  Serial.println("================================");
  Serial.println("SYSTEM READY");
  Serial.println("================================");
}

// =====================================================
// Main Loop
// =====================================================

void loop()
{
  // -------------------------------------------------
  // Read Temperature & Humidity
  // -------------------------------------------------

  float temp = dht.readTemperature();
  float hum = dht.readHumidity();

  // -------------------------------------------------
  // Read Accelerometer Data
  // -------------------------------------------------

  sensors_event_t event;
  accel.getEvent(&event);

  float x = event.acceleration.x;
  float y = event.acceleration.y;
  float z = event.acceleration.z;

  // -------------------------------------------------
  // Calculate Total Vibration
  // -------------------------------------------------

  float vibration =
      sqrt(x * x +
           y * y +
           z * z);

  // -------------------------------------------------
  // Display Sensor Data
  // -------------------------------------------------

  Serial.println();
  Serial.println("--------------------------------");

  if (!isnan(temp) && !isnan(hum))
  {
    Serial.print("Temperature = ");
    Serial.print(temp);
    Serial.println(" C");

    Serial.print("Humidity    = ");
    Serial.print(hum);
    Serial.println(" %");
  }
  else
  {
    Serial.println("DHT22 READ FAILED");
  }

  Serial.print("X Axis = ");
  Serial.print(x);

  Serial.print(" m/s^2   Y Axis = ");
  Serial.print(y);

  Serial.print(" m/s^2   Z Axis = ");
  Serial.print(z);
  Serial.println(" m/s^2");

  Serial.print("Total Vibration = ");
  Serial.print(vibration);
  Serial.println(" m/s^2");

  Serial.print(temp);
Serial.print(",");

Serial.print(hum);
Serial.print(",");

Serial.print(x);
Serial.print(",");

Serial.print(y);
Serial.print(",");

Serial.print(z);
Serial.print(",");

Serial.println(vibration);

  Serial.println("Motor Status : RUNNING");

  // -------------------------------------------------
  // Send Data To ThingSpeak
  // -------------------------------------------------

  ThingSpeak.setField(1, temp);
  ThingSpeak.setField(2, hum);
  ThingSpeak.setField(3, x);
  ThingSpeak.setField(4, y);
  ThingSpeak.setField(5, z);
  ThingSpeak.setField(6, vibration);

  int status =
      ThingSpeak.writeFields(
          channelID,
          writeAPIKey);

  if (status == 200)
  {
    Serial.println("ThingSpeak Upload : SUCCESS");
  }
  else
  {
    Serial.print("ThingSpeak Upload Failed. Error Code: ");
    Serial.println(status);
  }

  Serial.println("--------------------------------");

  // -------------------------------------------------
  // ThingSpeak Free Version Limit
  // Minimum 15 Seconds Delay
  // -------------------------------------------------

  delay(15000);
}