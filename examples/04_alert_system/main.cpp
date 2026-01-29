/**
 * @file main.cpp
 * @brief Example 04: Alert System Demo
 *
 * Demonstrates the AlertManager library with multi-LED status
 * indication and buzzer patterns.
 *
 * Learning Objectives:
 * - Understand non-blocking LED/buzzer control
 * - Use the AlertManager library
 * - Implement status-based alerting
 *
 * Hardware Required:
 * - Arduino Uno R4 WiFi
 * - DHT11 sensor connected to pin 2
 * - Green LED on pin 8
 * - Yellow LED on pin 9
 * - Red LED on pin 10
 * - Active buzzer on pin 11
 *
 * Wiring for LEDs:
 * - LED anode (+) -> Arduino pin through 220 ohm resistor
 * - LED cathode (-) -> GND
 *
 * @author IOT101 Course Staff
 */

#include <Arduino.h>
#include <DHT.h>
#include "config.h"
#include "SensorValidator.h"
#include "ComfortAnalyzer.h"
#include "AlertManager.h"

// Hardware objects
DHT dht(DHT_PIN, DHT_TYPE);
SensorValidator tempValidator(SensorType::TEMPERATURE);
SensorValidator humidValidator(SensorType::HUMIDITY);
ComfortAnalyzer comfortAnalyzer;
AlertManager alertManager(LED_GREEN_PIN, LED_YELLOW_PIN, LED_RED_PIN, BUZZER_PIN);

// Timing
const unsigned long READ_INTERVAL = 2000;
unsigned long lastReadTime = 0;

// Demo mode - cycle through alert levels
bool demoMode = true;
const unsigned long DEMO_CYCLE_INTERVAL = 5000;
unsigned long lastDemoCycle = 0;
int demoLevel = 0;

void runDemoMode() {
    unsigned long currentTime = millis();

    if (currentTime - lastDemoCycle >= DEMO_CYCLE_INTERVAL) {
        lastDemoCycle = currentTime;

        Serial.print(F("Demo: Setting alert level to "));

        switch (demoLevel) {
            case 0:
                alertManager.setAlertLevel(AlertLevel::NONE);
                Serial.println(F("NONE (all off)"));
                break;
            case 1:
                alertManager.setAlertLevel(AlertLevel::INFO);
                Serial.println(F("INFO (green LED)"));
                break;
            case 2:
                alertManager.setAlertLevel(AlertLevel::WARNING);
                Serial.println(F("WARNING (yellow blink + beeps)"));
                break;
            case 3:
                alertManager.setAlertLevel(AlertLevel::CRITICAL);
                Serial.println(F("CRITICAL (red fast blink + alarm)"));
                break;
        }

        demoLevel = (demoLevel + 1) % 4;
    }
}

void runSensorMode() {
    unsigned long currentTime = millis();

    if (currentTime - lastReadTime >= READ_INTERVAL) {
        lastReadTime = currentTime;

        // Read and validate sensor
        float temperature = dht.readTemperature();
        float humidity = dht.readHumidity();

        ValidationReport tempReport = tempValidator.validate(temperature);
        ValidationReport humidReport = humidValidator.validate(humidity);

        Serial.println(F("--- Alert System Status ---"));

        if (tempReport.isValid && humidReport.isValid) {
            // Analyze comfort
            ComfortAnalysis analysis = comfortAnalyzer.analyze(temperature, humidity);

            Serial.print(F("Temperature: "));
            Serial.print(temperature, 1);
            Serial.print(F(" C, Humidity: "));
            Serial.print(humidity, 1);
            Serial.println(F(" %"));

            Serial.print(F("Comfort: "));
            Serial.println(ComfortAnalyzer::getComfortLevelName(analysis.overallComfort));

            Serial.print(F("Recommendation: "));
            Serial.println(analysis.recommendation);

            // Set alert level based on comfort
            if (analysis.overallComfort == ComfortLevel::COMFORTABLE) {
                alertManager.setAlertLevel(AlertLevel::INFO);
            } else if (analysis.overallComfort == ComfortLevel::SLIGHT_DISCOMFORT ||
                       analysis.overallComfort == ComfortLevel::MODERATE_DISCOMFORT) {
                alertManager.setAlertLevel(AlertLevel::WARNING);
            } else {
                alertManager.setAlertLevel(AlertLevel::CRITICAL);
            }
        } else {
            // Sensor error - critical alert
            Serial.println(F("Sensor error detected!"));
            alertManager.setAlertLevel(AlertLevel::CRITICAL);
        }

        Serial.print(F("Alert Level: "));
        Serial.println(AlertManager::getAlertLevelName(alertManager.getAlertLevel()));
        Serial.println();
    }
}

void setup() {
    Serial.begin(115200);
    while (!Serial && millis() < 3000) {
        ;
    }

    Serial.println(F("===================================="));
    Serial.println(F("Example 04: Alert System Demo"));
    Serial.println(F("===================================="));
    Serial.println();

    // Initialize alert system
    alertManager.begin();

    Serial.println(F("Running LED/Buzzer self-test..."));
    alertManager.selfTest();
    Serial.println(F("Self-test complete!"));
    Serial.println();

    // Initialize DHT
    dht.begin();

    // Check if sensor is connected to decide mode
    delay(2000);
    float testTemp = dht.readTemperature();

    if (isnan(testTemp)) {
        Serial.println(F("No sensor detected - running DEMO MODE"));
        Serial.println(F("Demo will cycle through all alert levels"));
        demoMode = true;
    } else {
        Serial.println(F("Sensor detected - running SENSOR MODE"));
        Serial.println(F("Alerts based on actual comfort levels"));
        demoMode = false;
    }

    Serial.println();
}

void loop() {
    // IMPORTANT: Always call update() to maintain non-blocking operation
    alertManager.update();

    // Run appropriate mode
    if (demoMode) {
        runDemoMode();
    } else {
        runSensorMode();
    }
}
