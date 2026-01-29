/**
 * @file main.cpp
 * @brief IOT101 Smart Classroom - Main Application
 *
 * Progressive lab implementation for Arduino Uno R4 WiFi.
 * Uncomment the appropriate LAB_VERSION to enable features.
 *
 * Lab Progression:
 * - Lab 1: Basic LED blink (environment verification)
 * - Lab 2: DHT11 sensor reading
 * - Lab 3: Data validation integration
 * - Lab 4: Alert system with comfort analysis
 * - Lab 5: CI/CD ready (same as Lab 4)
 * - Lab 6: Full system with cloud connectivity
 */

#include <Arduino.h>

// =============================================================================
// Configuration - Set lab version here or via build flag (-D LAB_VERSION=X)
// =============================================================================

#ifndef LAB_VERSION
    #define LAB_VERSION 1  // Default: change this to progress through labs (1-6)
#endif

// Lab 2+: DHT11 sensor
#if LAB_VERSION >= 2
    #include <DHT.h>
    #include "config.h"
#endif

// Lab 3+: Sensor validation
#if LAB_VERSION >= 3
    #include "SensorValidator.h"
#endif

// Lab 4+: Alert system and comfort analysis
#if LAB_VERSION >= 4
    #include "ComfortAnalyzer.h"
    #include "AlertManager.h"
#endif

// Lab 6: Cloud connectivity
#if LAB_VERSION >= 6
    #include "CloudConnector.h"
    #include "secrets.h"
#endif

// =============================================================================
// Global Objects
// =============================================================================

#if LAB_VERSION >= 2
    DHT dht(DHT_PIN, DHT_TYPE);
#endif

#if LAB_VERSION >= 3
    SensorValidator tempValidator(SensorType::TEMPERATURE);
    SensorValidator humidValidator(SensorType::HUMIDITY);
#endif

#if LAB_VERSION >= 4
    ComfortAnalyzer comfortAnalyzer;
    AlertManager alertManager(LED_GREEN_PIN, LED_YELLOW_PIN, LED_RED_PIN, BUZZER_PIN);
#endif

#if LAB_VERSION >= 6
    CloudConnector cloudConnector(WIFI_SSID, WIFI_PASSWORD, THINGSPEAK_WRITE_API_KEY);
#endif

// =============================================================================
// Timing Variables (non-blocking)
// =============================================================================

unsigned long lastSensorRead = 0;
unsigned long lastDisplayUpdate = 0;

#if LAB_VERSION >= 6
    unsigned long lastCloudUpload = 0;
#endif

// =============================================================================
// Current Readings Storage
// =============================================================================

float currentTemperature = 0.0f;
float currentHumidity = 0.0f;
bool dataValid = false;

// =============================================================================
// Setup Function
// =============================================================================

void setup() {
    // Initialize serial communication
    Serial.begin(115200);
    while (!Serial && millis() < 3000) {
        ; // Wait for serial port (with timeout for standalone operation)
    }

    Serial.println(F("================================"));
    Serial.println(F("IOT101 Smart Classroom System"));
    Serial.print(F("Lab Version: "));
    Serial.println(LAB_VERSION);
    Serial.println(F("================================"));

#if LAB_VERSION == 1
    // Lab 1: Basic LED setup
    pinMode(LED_BUILTIN, OUTPUT);
    Serial.println(F("Lab 1: LED Blink Test"));
    Serial.println(F("Built-in LED should be blinking..."));
#endif

#if LAB_VERSION >= 2
    // Lab 2+: Initialize DHT sensor
    dht.begin();
    Serial.println(F("DHT11 sensor initialized"));
#endif

#if LAB_VERSION >= 4
    // Lab 4+: Initialize alert system
    alertManager.begin();
    alertManager.selfTest();
    Serial.println(F("Alert system initialized and tested"));
#endif

#if LAB_VERSION >= 6
    // Lab 6: Initialize cloud connectivity
    Serial.println(F("Initializing WiFi..."));
    if (cloudConnector.begin()) {
        WiFiStatus status = cloudConnector.connect();
        if (status == WiFiStatus::CONNECTED) {
            char ipBuffer[16];
            cloudConnector.getIPAddress(ipBuffer, sizeof(ipBuffer));
            Serial.print(F("Connected! IP: "));
            Serial.println(ipBuffer);
        } else {
            Serial.println(F("WiFi connection failed!"));
        }
    }
#endif

    Serial.println(F("Setup complete!"));
    Serial.println();
}

// =============================================================================
// Main Loop
// =============================================================================

void loop() {
    unsigned long currentTime = millis();

// ---------------------------------------------------------------------------
// Lab 1: Simple LED Blink
// ---------------------------------------------------------------------------
#if LAB_VERSION == 1
    static bool ledState = false;
    static unsigned long lastBlink = 0;

    if (currentTime - lastBlink >= 1000) {
        lastBlink = currentTime;
        ledState = !ledState;
        digitalWrite(LED_BUILTIN, ledState ? HIGH : LOW);
    }
#endif

// ---------------------------------------------------------------------------
// Lab 2+: Sensor Reading
// ---------------------------------------------------------------------------
#if LAB_VERSION >= 2
    if (currentTime - lastSensorRead >= SENSOR_READ_INTERVAL) {
        lastSensorRead = currentTime;

        // Read sensor values
        float temperature = dht.readTemperature();
        float humidity = dht.readHumidity();

    #if LAB_VERSION == 2
        // Lab 2: Basic reading without validation
        if (!isnan(temperature) && !isnan(humidity)) {
            currentTemperature = temperature;
            currentHumidity = humidity;
            dataValid = true;
        } else {
            Serial.println(F("ERROR: Failed to read sensor!"));
            dataValid = false;
        }
    #endif

    #if LAB_VERSION >= 3
        // Lab 3+: Validated reading
        ValidationReport tempReport = tempValidator.validate(temperature);
        ValidationReport humidReport = humidValidator.validate(humidity);

        if (tempReport.isValid && humidReport.isValid) {
            currentTemperature = temperature;
            currentHumidity = humidity;
            dataValid = true;
        } else {
            dataValid = false;
            if (!tempReport.isValid) {
                Serial.print(F("Temperature validation error: "));
                Serial.println(tempReport.errorMessage);
            }
            if (!humidReport.isValid) {
                Serial.print(F("Humidity validation error: "));
                Serial.println(humidReport.errorMessage);
            }
        }
    #endif

    #if LAB_VERSION >= 4
        // Lab 4+: Comfort analysis and alerts
        if (dataValid) {
            ComfortAnalysis analysis = comfortAnalyzer.analyze(currentTemperature,
                                                               currentHumidity);

            // Set alert level based on comfort analysis
            if (analysis.overallComfort == ComfortLevel::COMFORTABLE) {
                alertManager.setAlertLevel(AlertLevel::INFO);
            } else if (analysis.overallComfort == ComfortLevel::SLIGHT_DISCOMFORT ||
                       analysis.overallComfort == ComfortLevel::MODERATE_DISCOMFORT) {
                alertManager.setAlertLevel(AlertLevel::WARNING);
            } else if (analysis.overallComfort == ComfortLevel::SEVERE_DISCOMFORT) {
                alertManager.setAlertLevel(AlertLevel::CRITICAL);
            }
        } else {
            alertManager.setAlertLevel(AlertLevel::CRITICAL);  // Sensor error
        }
    #endif
    }
#endif

// ---------------------------------------------------------------------------
// Lab 4+: Update Alert System (must be called every loop)
// ---------------------------------------------------------------------------
#if LAB_VERSION >= 4
    alertManager.update();
#endif

// ---------------------------------------------------------------------------
// Lab 6: Cloud Upload
// ---------------------------------------------------------------------------
#if LAB_VERSION >= 6
    // Maintain WiFi connection
    cloudConnector.maintain();

    // Upload data at configured interval
    if (dataValid && cloudConnector.canUpload() &&
        currentTime - lastCloudUpload >= CLOUD_UPLOAD_INTERVAL) {
        lastCloudUpload = currentTime;

        ComfortAnalysis analysis = comfortAnalyzer.analyze(currentTemperature,
                                                           currentHumidity);

        SensorData data(
            currentTemperature,
            currentHumidity,
            static_cast<uint8_t>(analysis.overallComfort),
            static_cast<uint8_t>(alertManager.getAlertLevel())
        );

        UploadResult result = cloudConnector.upload(data);

        if (result == UploadResult::SUCCESS) {
            Serial.println(F("Data uploaded to ThingSpeak"));
        } else {
            Serial.print(F("Upload failed: "));
            Serial.println(CloudConnector::getUploadResultName(result));
        }
    }
#endif

// ---------------------------------------------------------------------------
// Display Update (all labs)
// ---------------------------------------------------------------------------
#if LAB_VERSION >= 2
    if (currentTime - lastDisplayUpdate >= DISPLAY_UPDATE_INTERVAL) {
        lastDisplayUpdate = currentTime;

        Serial.println(F("--- Sensor Reading ---"));
        if (dataValid) {
            Serial.print(F("Temperature: "));
            Serial.print(currentTemperature, 1);
            Serial.println(F(" C"));

            Serial.print(F("Humidity: "));
            Serial.print(currentHumidity, 1);
            Serial.println(F(" %"));

    #if LAB_VERSION >= 4
            ComfortAnalysis analysis = comfortAnalyzer.analyze(currentTemperature,
                                                               currentHumidity);
            Serial.print(F("Comfort: "));
            Serial.println(ComfortAnalyzer::getComfortLevelName(analysis.overallComfort));
            Serial.print(F("Recommendation: "));
            Serial.println(analysis.recommendation);
    #endif

    #if LAB_VERSION >= 6
            Serial.print(F("WiFi: "));
            Serial.println(CloudConnector::getWiFiStatusName(cloudConnector.getWiFiStatus()));
            Serial.print(F("Uploads: "));
            Serial.print(cloudConnector.getUploadCount());
            Serial.print(F(" (Failed: "));
            Serial.print(cloudConnector.getFailureCount());
            Serial.println(F(")"));
    #endif
        } else {
            Serial.println(F("Waiting for valid data..."));
        }
        Serial.println();
    }
#endif
}
