# Changelog

All notable changes to the IOT101 Smart Classroom project will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.0.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [1.0.0] - 2024-01-01

### Added

- Initial release of IOT101 Smart Classroom project
- **SensorValidator Library**
  - NaN detection for sensor failures
  - Range validation for temperature (-40 to 80°C) and humidity (0-100%)
  - Unrealistic change detection (max 5°C/10% per reading)
  - Stuck sensor detection (10 consecutive identical readings)
- **ComfortAnalyzer Library**
  - ASHRAE 55-based comfort zone classification
  - Temperature zones: Critical Cold → Critical Hot
  - Humidity zones: Very Dry → Very Humid
  - Recommendation generation
- **AlertManager Library**
  - Non-blocking LED control (solid/blink slow/blink fast)
  - Buzzer patterns (single/double/triple beep, alarm)
  - Four alert levels: None, Info, Warning, Critical
- **CloudConnector Library**
  - WiFi connection management for Arduino Uno R4 WiFi
  - ThingSpeak HTTP POST integration
  - Rate limiting (15 second minimum interval)
  - Connection status monitoring
- **Main Application**
  - Progressive lab versions (1-6) via preprocessor
  - Non-blocking sensor reading loop
  - Serial output with formatted data
- **Unit Tests**
  - 22 tests for SensorValidator
  - 17 tests for ComfortAnalyzer
  - Unity test framework integration
- **Example Programs**
  - 01_blink: Environment verification
  - 02_dht11_basic: Basic sensor reading
  - 03_validation_demo: Validation showcase
  - 04_alert_system: LED/buzzer demo
- **Documentation**
  - Complete README with quick start
  - Architecture guide
  - Troubleshooting guide
  - Lab report template
  - 6 detailed lab manuals (2 hours each)
- **CI/CD**
  - GitHub Actions workflow
  - Build verification for all lab versions
  - Unit test automation
  - PR template

### Hardware Support

- Arduino Uno R4 WiFi
- DHT11 temperature/humidity sensor
- Multi-color LED indicators
- Active buzzer

### Lab Curriculum

1. Environment Setup & LED Blink
2. Sensor Interface & Serial Output
3. Data Validation & Unit Testing
4. Alert System & State Machines
5. CI/CD Pipeline & Code Review
6. Cloud Integration & Dashboard
