/**
 * @file main.cpp
 * @brief Example 01: LED Blink - Environment Verification
 *
 * This simple example verifies your development environment is working.
 * The built-in LED should blink at 1 Hz (1 second on, 1 second off).
 *
 * Learning Objectives:
 * - Verify PlatformIO installation
 * - Understand basic Arduino program structure
 * - Practice uploading code to Arduino Uno R4 WiFi
 *
 * Hardware Required:
 * - Arduino Uno R4 WiFi (built-in LED on pin 13)
 *
 * @author IOT101 Course Staff
 */

#include <Arduino.h>

// LED pin (built-in LED on Arduino Uno R4 WiFi)
const int LED_PIN = LED_BUILTIN;

// Blink interval in milliseconds
const unsigned long BLINK_INTERVAL = 1000;

// Track last toggle time for non-blocking blink
unsigned long lastBlinkTime = 0;
bool ledState = false;

void setup() {
    // Initialize serial for debugging
    Serial.begin(115200);
    while (!Serial && millis() < 3000) {
        ; // Wait for serial (with timeout)
    }

    Serial.println(F("================================="));
    Serial.println(F("Example 01: LED Blink"));
    Serial.println(F("================================="));
    Serial.println(F("The LED should be blinking now!"));
    Serial.println();

    // Configure LED pin as output
    pinMode(LED_PIN, OUTPUT);

    // Start with LED off
    digitalWrite(LED_PIN, LOW);
}

void loop() {
    unsigned long currentTime = millis();

    // Non-blocking blink using millis()
    if (currentTime - lastBlinkTime >= BLINK_INTERVAL) {
        lastBlinkTime = currentTime;

        // Toggle LED state
        ledState = !ledState;
        digitalWrite(LED_PIN, ledState ? HIGH : LOW);

        // Print state to serial (for debugging)
        Serial.print(F("LED: "));
        Serial.println(ledState ? "ON" : "OFF");
    }
}
