/**
 * @file main.cpp
 * @brief Example 02: DHT11 Basic Reading
 *
 * Demonstrates basic DHT11 sensor reading without validation.
 * Outputs temperature and humidity to the serial monitor.
 *
 * Learning Objectives:
 * - Connect and read from DHT11 sensor
 * - Understand sensor timing requirements
 * - Handle basic sensor errors (NaN)
 *
 * Hardware Required:
 * - Arduino Uno R4 WiFi
 * - DHT11 sensor connected to pin 2
 *
 * Wiring:
 * - DHT11 VCC -> Arduino 5V
 * - DHT11 GND -> Arduino GND
 * - DHT11 DATA -> Arduino Pin 2 (with 10k pull-up to 5V)
 *
 * @author IOT101 Course Staff
 */

#include <Arduino.h>
#include <DHT.h>
#include "config.h"

// Initialize DHT sensor
DHT dht(DHT_PIN, DHT_TYPE);

// Reading interval (DHT11 needs at least 2 seconds between reads)
const unsigned long READ_INTERVAL = 2000;

unsigned long lastReadTime = 0;
int successfulReads = 0;
int failedReads = 0;

void setup() {
    // Initialize serial
    Serial.begin(115200);
    while (!Serial && millis() < 3000) {
        ;
    }

    Serial.println(F("================================="));
    Serial.println(F("Example 02: DHT11 Basic Reading"));
    Serial.println(F("================================="));
    Serial.print(F("DHT Pin: "));
    Serial.println(DHT_PIN);
    Serial.println();

    // Initialize DHT sensor
    dht.begin();

    Serial.println(F("Waiting for first reading..."));
    delay(2000);  // Initial delay for sensor stabilization
}

void loop() {
    unsigned long currentTime = millis();

    // Read sensor at defined interval
    if (currentTime - lastReadTime >= READ_INTERVAL) {
        lastReadTime = currentTime;

        // Read temperature and humidity
        float temperature = dht.readTemperature();
        float humidity = dht.readHumidity();

        // Check for read failures
        if (isnan(temperature) || isnan(humidity)) {
            failedReads++;
            Serial.println(F("ERROR: Failed to read from DHT sensor!"));
            Serial.print(F("  Temperature: "));
            Serial.println(isnan(temperature) ? "NaN (error)" : "OK");
            Serial.print(F("  Humidity: "));
            Serial.println(isnan(humidity) ? "NaN (error)" : "OK");
        } else {
            successfulReads++;

            // Display readings
            Serial.println(F("--- DHT11 Reading ---"));
            Serial.print(F("Temperature: "));
            Serial.print(temperature, 1);
            Serial.println(F(" C"));

            Serial.print(F("Humidity: "));
            Serial.print(humidity, 1);
            Serial.println(F(" %"));

            // Calculate heat index
            float heatIndex = dht.computeHeatIndex(temperature, humidity, false);
            Serial.print(F("Heat Index: "));
            Serial.print(heatIndex, 1);
            Serial.println(F(" C"));
        }

        // Statistics
        Serial.print(F("Stats - Success: "));
        Serial.print(successfulReads);
        Serial.print(F(", Failed: "));
        Serial.println(failedReads);
        Serial.println();
    }
}
