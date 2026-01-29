# Lab 02: Sensor Interface and Serial Output

**Duration**: 2 hours
**Difficulty**: Beginner-Intermediate
**Prerequisites**: Lab 01 completed

---

## Learning Objectives

By the end of this lab, you will be able to:

1. Wire the DHT11 sensor correctly to the Arduino
2. Read temperature and humidity values
3. Understand sensor timing requirements
4. Handle basic sensor errors
5. Format and display data on the Serial Monitor

---

## Materials Required

| Item | Quantity | Notes |
|------|----------|-------|
| Arduino Uno R4 WiFi | 1 | From Lab 01 |
| DHT11 Sensor Module | 1 | 3 or 4 pin version |
| Breadboard | 1 | |
| Jumper Wires | 4 | Male-to-male |
| 10kΩ Resistor | 1 | Optional if module has built-in |

---

## Part 1: Understanding the DHT11 Sensor (20 minutes)

### 1.1 DHT11 Specifications

| Parameter | Range | Accuracy |
|-----------|-------|----------|
| Temperature | 0-50°C | ±2°C |
| Humidity | 20-90% RH | ±5% |
| Sampling Rate | 1 Hz | Max 1 reading/second |

### 1.2 Pin Configuration

**3-Pin Module Version**:
| Pin | Connection |
|-----|------------|
| VCC (or +) | Arduino 5V |
| DATA (or S) | Arduino D2 |
| GND (or -) | Arduino GND |

**4-Pin Bare Sensor Version**:
| Pin | Connection |
|-----|------------|
| Pin 1 (VCC) | Arduino 5V |
| Pin 2 (DATA) | Arduino D2 + 10kΩ to 5V |
| Pin 3 | Not connected |
| Pin 4 (GND) | Arduino GND |

### 1.3 Why the Pull-up Resistor?

The DHT11 uses an open-drain output. The pull-up resistor ensures:
- Logic HIGH when sensor is not driving the line
- Stable signal transitions
- Proper voltage levels

**Note**: Most DHT11 modules include a built-in pull-up resistor.

---

## Part 2: Hardware Setup (25 minutes)

### 2.1 Wiring Diagram

```
Arduino Uno R4 WiFi          DHT11 Module
┌─────────────────┐          ┌─────────┐
│                 │          │  DHT11  │
│              5V ├──────────┤ VCC (+) │
│                 │          │         │
│              D2 ├──────────┤  DATA   │
│                 │          │         │
│             GND ├──────────┤ GND (-) │
│                 │          │         │
└─────────────────┘          └─────────┘
```

### 2.2 Step-by-Step Wiring

1. **Power off the Arduino** (disconnect USB)
2. Insert the DHT11 module into the breadboard
3. Connect VCC to Arduino 5V (red wire)
4. Connect GND to Arduino GND (black wire)
5. Connect DATA to Arduino D2 (yellow wire)
6. Double-check all connections

### 2.3 Connection Verification Checklist

- [ ] VCC connected to 5V (NOT 3.3V)
- [ ] GND connected to GND
- [ ] DATA connected to D2
- [ ] No loose connections
- [ ] No short circuits

**Exercise 2.1**: Take a photo of your wiring for your lab report.

---

## Part 3: Software Configuration (20 minutes)

### 3.1 Update Lab Version

In `src/main.cpp`, change:

```cpp
#define LAB_VERSION 2
```

### 3.2 Review the Configuration

Open `include/config.h` and find:

```cpp
#define DHT_PIN 2
#define DHT_TYPE DHT11
#define SENSOR_READ_INTERVAL 2000
```

**Exercise 3.1**: Why is the read interval 2000ms?

### 3.3 Understand the DHT Library

The Adafruit DHT library provides:

```cpp
DHT dht(DHT_PIN, DHT_TYPE);  // Create sensor object

dht.begin();                  // Initialize sensor

float temp = dht.readTemperature();  // Read temperature (°C)
float humid = dht.readHumidity();    // Read humidity (%)
```

### 3.4 Build and Upload

```bash
pio run -e uno_r4_wifi -t upload
```

---

## Part 4: Reading Sensor Data (30 minutes)

### 4.1 Expected Serial Output

Open the Serial Monitor (115200 baud):

```
================================
IOT101 Smart Classroom System
Lab Version: 2
================================
DHT11 sensor initialized
Setup complete!

--- Sensor Reading ---
Temperature: 23.0 C
Humidity: 45.0 %

--- Sensor Reading ---
Temperature: 23.0 C
Humidity: 46.0 %
```

### 4.2 Understanding NaN

If the sensor fails to respond, you'll see:

```
ERROR: Failed to read sensor!
```

`NaN` (Not a Number) is returned when:
- Sensor not connected
- Wiring error
- Reading too fast (< 2 seconds apart)
- Sensor malfunction

### 4.3 Handling Errors

In Lab 2, error handling is simple:

```cpp
if (isnan(temperature) || isnan(humidity)) {
    Serial.println(F("ERROR: Failed to read sensor!"));
    dataValid = false;
}
```

### 4.4 Experiment with the Sensor

**Exercise 4.1**: Record readings for 5 minutes. Are they stable?

**Exercise 4.2**: Gently breathe on the sensor. How do the readings change?

**Exercise 4.3**: Cover the sensor with your hand. What happens to temperature?

---

## Part 5: Exploring the Example (20 minutes)

### 5.1 Run the DHT11 Example

Copy the example to src:

```bash
cp examples/02_dht11_basic/main.cpp src/main.cpp
pio run -e uno_r4_wifi -t upload
```

### 5.2 Additional Features

The example includes:

1. **Heat Index Calculation**: Feels-like temperature
2. **Statistics Tracking**: Success/failure counts
3. **Detailed Error Messages**: Which value failed

### 5.3 Compare Output

```
=================================
Example 02: DHT11 Basic Reading
=================================
DHT Pin: 2

Waiting for first reading...
--- DHT11 Reading ---
Temperature: 23.5 C
Humidity: 48.0 %
Heat Index: 23.2 C
Stats - Success: 1, Failed: 0
```

**Exercise 5.1**: What is the heat index formula?

---

## Part 6: Data Logging Practice (15 minutes)

### 6.1 Manual Data Collection

Record 10 consecutive readings in a table:

| Reading # | Temperature (°C) | Humidity (%) | Time |
|-----------|------------------|--------------|------|
| 1 | | | |
| 2 | | | |
| ... | | | |
| 10 | | | |

### 6.2 Calculate Statistics

From your data, calculate:
- Average temperature
- Average humidity
- Max/Min temperature
- Max/Min humidity

### 6.3 Restore Main Program

```bash
git checkout src/main.cpp
```

Or manually set `LAB_VERSION 2`.

---

## Discussion Questions

1. Why does the DHT11 require a minimum 2-second interval between readings?

2. What is the difference between temperature and heat index?

3. If the humidity reads 100%, what might be happening?

4. Why do we use `isnan()` instead of comparing to a value?

5. What would happen if we connected VCC to 3.3V instead of 5V?

---

## Troubleshooting

### All readings are NaN

1. Check wiring against diagram
2. Ensure VCC is connected to 5V
3. Verify DATA is on pin D2
4. Try a 10kΩ pull-up if module doesn't have one

### Readings fluctuate wildly

1. Move sensor away from heat sources
2. Ensure stable power supply
3. Check for loose connections

### Temperature seems wrong

1. Compare to a reference thermometer
2. Allow 10 minutes for sensor to stabilize
3. Keep sensor away from electronics (they generate heat)

---

## Submission Checklist

- [ ] DHT11 successfully wired
- [ ] Valid temperature and humidity readings
- [ ] Data table with 10 readings completed
- [ ] Statistics calculated
- [ ] Discussion questions answered
- [ ] Lab report completed

---

## Next Lab Preview

In Lab 03, you will:
- Add data validation to catch sensor errors
- Write unit tests for the validation logic
- Learn test-driven development (TDD)

**Prepare**: Review the SensorValidator library in `lib/SensorValidator/`.
