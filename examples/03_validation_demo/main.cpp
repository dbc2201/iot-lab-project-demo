/**
 * @file main.cpp
 * @brief Example 03: Sensor Validation Demo
 *
 * Demonstrates the SensorValidator library capabilities including:
 * - NaN detection
 * - Range validation
 * - Unrealistic change detection
 * - Stuck sensor detection
 *
 * Learning Objectives:
 * - Understand data validation importance
 * - Use the SensorValidator library
 * - Interpret validation error messages
 *
 * Hardware Required:
 * - Arduino Uno R4 WiFi
 * - DHT11 sensor connected to pin 2
 *
 * @author IOT101 Course Staff
 */

#include <Arduino.h>
#include <DHT.h>
#include "config.h"
#include "SensorValidator.h"

// Initialize DHT sensor
DHT dht(DHT_PIN, DHT_TYPE);

// Create validators for temperature and humidity
SensorValidator tempValidator(SensorType::TEMPERATURE);
SensorValidator humidValidator(SensorType::HUMIDITY);

// Timing
const unsigned long READ_INTERVAL = 2000;
unsigned long lastReadTime = 0;

// Statistics
int validReadings = 0;
int invalidReadings = 0;

void printValidationResult(const char* sensorName, const ValidationReport& report) {
    Serial.print(sensorName);
    Serial.print(F(": "));

    if (report.isValid) {
        Serial.print(report.originalValue, 1);
        Serial.println(F(" [VALID]"));
    } else {
        Serial.print(F("[INVALID] "));
        Serial.println(report.errorMessage);
    }
}

void setup() {
    Serial.begin(115200);
    while (!Serial && millis() < 3000) {
        ;
    }

    Serial.println(F("====================================="));
    Serial.println(F("Example 03: Sensor Validation Demo"));
    Serial.println(F("====================================="));
    Serial.println();

    // Display validation ranges
    Serial.println(F("Validation Configuration:"));
    Serial.print(F("  Temperature range: "));
    Serial.print(SensorValidator::getMinRange(SensorType::TEMPERATURE), 0);
    Serial.print(F(" to "));
    Serial.print(SensorValidator::getMaxRange(SensorType::TEMPERATURE), 0);
    Serial.println(F(" C"));

    Serial.print(F("  Humidity range: "));
    Serial.print(SensorValidator::getMinRange(SensorType::HUMIDITY), 0);
    Serial.print(F(" to "));
    Serial.print(SensorValidator::getMaxRange(SensorType::HUMIDITY), 0);
    Serial.println(F(" %"));

    Serial.print(F("  Max temp change: "));
    Serial.print(SensorValidator::getMaxRealisticChange(SensorType::TEMPERATURE), 0);
    Serial.println(F(" C/reading"));

    Serial.print(F("  Max humidity change: "));
    Serial.print(SensorValidator::getMaxRealisticChange(SensorType::HUMIDITY), 0);
    Serial.println(F(" %/reading"));

    Serial.println();

    // Initialize DHT
    dht.begin();
    delay(2000);

    Serial.println(F("Starting sensor monitoring..."));
    Serial.println();
}

void loop() {
    unsigned long currentTime = millis();

    if (currentTime - lastReadTime >= READ_INTERVAL) {
        lastReadTime = currentTime;

        // Read raw values
        float temperature = dht.readTemperature();
        float humidity = dht.readHumidity();

        Serial.println(F("--- Validation Check ---"));

        // Validate temperature
        ValidationReport tempReport = tempValidator.validate(temperature);
        printValidationResult("Temperature", tempReport);

        // Validate humidity
        ValidationReport humidReport = humidValidator.validate(humidity);
        printValidationResult("Humidity", humidReport);

        // Update statistics
        if (tempReport.isValid && humidReport.isValid) {
            validReadings++;
        } else {
            invalidReadings++;
        }

        // Show validator state
        Serial.println(F("Validator State:"));
        Serial.print(F("  Temp stuck count: "));
        Serial.println(tempValidator.getStuckCount());
        Serial.print(F("  Humid stuck count: "));
        Serial.println(humidValidator.getStuckCount());

        // Show statistics
        float successRate = 0;
        if (validReadings + invalidReadings > 0) {
            successRate = (float)validReadings / (validReadings + invalidReadings) * 100;
        }

        Serial.println(F("Statistics:"));
        Serial.print(F("  Valid: "));
        Serial.print(validReadings);
        Serial.print(F(", Invalid: "));
        Serial.print(invalidReadings);
        Serial.print(F(" ("));
        Serial.print(successRate, 1);
        Serial.println(F("% success rate)"));

        Serial.println();
    }
}
