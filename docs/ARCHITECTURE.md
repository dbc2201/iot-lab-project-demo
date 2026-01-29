# IOT101 Smart Classroom - Architecture Guide

## System Overview

The Smart Classroom system monitors environmental conditions and provides real-time feedback through visual/audio alerts and cloud data logging.

```
┌─────────────────────────────────────────────────────────────────────┐
│                        Arduino Uno R4 WiFi                          │
│                                                                      │
│  ┌──────────┐    ┌─────────────────┐    ┌──────────────────┐       │
│  │  DHT11   │───▶│ SensorValidator │───▶│ ComfortAnalyzer  │       │
│  │  Sensor  │    └─────────────────┘    └────────┬─────────┘       │
│  └──────────┘                                     │                  │
│                                                   ▼                  │
│  ┌──────────┐    ┌─────────────────┐    ┌──────────────────┐       │
│  │   LEDs   │◀───│  AlertManager   │◀───│    Main Loop     │       │
│  │  Buzzer  │    └─────────────────┘    └────────┬─────────┘       │
│  └──────────┘                                     │                  │
│                                                   ▼                  │
│  ┌──────────┐    ┌─────────────────┐    ┌──────────────────┐       │
│  │  WiFi    │◀───│ CloudConnector  │◀───│    Upload Data   │       │
│  │ Module   │    └─────────────────┘    └──────────────────┘       │
│  └──────────┘                                                        │
│                                                                      │
└─────────────────────────────────────────────────────────────────────┘
                                    │
                                    ▼
                        ┌───────────────────┐
                        │    ThingSpeak     │
                        │   Cloud Platform  │
                        └───────────────────┘
```

## Data Flow

### 1. Sensor Reading Phase

```
DHT11 → Read Temperature/Humidity → Raw float values
```

The DHT11 sensor is polled every 2 seconds (minimum interval for reliable readings). Raw values may be NaN if the sensor fails to respond.

### 2. Validation Phase

```
Raw Values → SensorValidator → Validated Values or Error
```

The SensorValidator performs four checks:
1. **NaN Detection**: Catches sensor read failures
2. **Range Validation**: Ensures values are within physical limits
3. **Realistic Change Detection**: Flags sudden impossible jumps
4. **Stuck Sensor Detection**: Identifies frozen sensors

### 3. Analysis Phase

```
Valid Values → ComfortAnalyzer → Comfort Level + Recommendation
```

Based on ASHRAE Standard 55, the analyzer classifies conditions:

| Temperature Zone | Range (°C) |
|-----------------|------------|
| Critical Cold | < 15 |
| Too Cold | 15-18 |
| Slightly Cool | 18-20 |
| Comfortable | 20-26 |
| Slightly Warm | 26-28 |
| Too Hot | 28-32 |
| Critical Hot | > 32 |

| Humidity Zone | Range (%) |
|--------------|-----------|
| Very Dry | < 25 |
| Dry | 25-30 |
| Comfortable | 30-60 |
| Humid | 60-70 |
| Very Humid | > 70 |

### 4. Alert Phase

```
Comfort Level → AlertManager → LED States + Buzzer Patterns
```

| Alert Level | LED State | Buzzer |
|-------------|-----------|--------|
| NONE | All off | Silent |
| INFO | Green solid | Silent |
| WARNING | Yellow blink | Double beep |
| CRITICAL | Red fast blink | Alarm pattern |

### 5. Cloud Upload Phase

```
Sensor Data → CloudConnector → ThingSpeak HTTP POST
```

Data is uploaded every 15 seconds (ThingSpeak rate limit). Fields:
- Field 1: Temperature (°C)
- Field 2: Humidity (%)
- Field 3: Comfort Level (0-3)
- Field 4: Alert Status (0-3)

## Non-Blocking Design

All operations use `millis()` for timing instead of `delay()`:

```cpp
// BAD - Blocking
void loop() {
    readSensor();
    delay(2000);  // Blocks everything for 2 seconds
}

// GOOD - Non-blocking
unsigned long lastRead = 0;
void loop() {
    if (millis() - lastRead >= 2000) {
        lastRead = millis();
        readSensor();
    }
    alertManager.update();  // Still runs every loop
}
```

## Library Dependencies

```
Main Application
      │
      ├── SensorValidator (no dependencies)
      │
      ├── ComfortAnalyzer (no dependencies)
      │
      ├── AlertManager (no dependencies)
      │
      └── CloudConnector
              └── WiFiS3 (Arduino library)
```

## Memory Considerations

| Resource | Usage | Notes |
|----------|-------|-------|
| Flash | ~45KB | Fits comfortably in 256KB |
| SRAM | ~4KB | Well under 32KB limit |
| Stack | ~2KB | Avoid deep recursion |

Tips for memory optimization:
- Use `F()` macro for string literals
- Avoid `String` class (use char arrays)
- Keep global objects minimal

## Error Handling Strategy

```
Layer 1: Sensor Validation
├── NaN → Report error, skip processing
├── Out of Range → Report error, skip processing
├── Unrealistic Change → Report warning, use previous value
└── Stuck Sensor → Report warning, continue with caution

Layer 2: Cloud Upload
├── WiFi Disconnect → Automatic reconnection attempt
├── Rate Limited → Wait for next interval
├── HTTP Error → Increment failure counter, retry next cycle
└── Invalid API Key → Log error, disable uploads

Layer 3: Alert System
└── Sensor Error → Set CRITICAL alert level
```

## Testing Architecture

```
┌──────────────────────────────────────────────────────────────┐
│                     Native Test Environment                   │
│                                                               │
│  ┌─────────────────┐  ┌─────────────────┐                   │
│  │ SensorValidator │  │ ComfortAnalyzer │                   │
│  │     Tests       │  │     Tests       │                   │
│  └─────────────────┘  └─────────────────┘                   │
│           │                    │                              │
│           └────────┬───────────┘                              │
│                    ▼                                          │
│           ┌─────────────────┐                                │
│           │  Unity Framework │                                │
│           └─────────────────┘                                │
└──────────────────────────────────────────────────────────────┘
```

The `NATIVE_BUILD` preprocessor flag allows libraries to compile without Arduino dependencies for desktop testing.

## Extensibility Points

### Adding a New Sensor

1. Create validation rules in `SensorValidator`
2. Add comfort zones in `ComfortAnalyzer`
3. Update cloud fields in `CloudConnector`
4. Add display output in main loop

### Adding a New Alert Type

1. Extend `AlertLevel` enum
2. Add LED/buzzer pattern in `applyAlertLevel()`
3. Update `getAlertLevelName()`

### Adding a New Cloud Platform

1. Create new connector class (similar pattern to CloudConnector)
2. Implement `begin()`, `connect()`, `upload()` methods
3. Add configuration to `secrets.h.template`
