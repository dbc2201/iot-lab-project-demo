# Lab 04: Alert System and State Machines

**Duration**: 2 hours
**Difficulty**: Intermediate
**Prerequisites**: Labs 01-03 completed

---

## Learning Objectives

By the end of this lab, you will be able to:

1. Wire multiple LEDs and a buzzer to the Arduino
2. Understand non-blocking timing for concurrent operations
3. Implement state machine patterns
4. Use the AlertManager and ComfortAnalyzer libraries
5. Create responsive embedded systems

---

## Materials Required

| Item | Quantity | Notes |
|------|----------|-------|
| Arduino Uno R4 WiFi | 1 | With DHT11 from previous labs |
| LED (Green) | 1 | 5mm, any shade of green |
| LED (Yellow) | 1 | 5mm, or orange |
| LED (Red) | 1 | 5mm |
| 220Ω Resistors | 3 | For LEDs |
| Active Buzzer | 1 | 5V, active type |
| Breadboard | 1 | From previous labs |
| Jumper Wires | 8 | Male-to-male |

---

## Part 1: Understanding the Alert System (15 minutes)

### 1.1 Alert Levels

| Level | LED State | Buzzer | Meaning |
|-------|-----------|--------|---------|
| NONE | All off | Silent | System idle |
| INFO | Green solid | Silent | Normal operation |
| WARNING | Yellow blink | Double beep | Attention needed |
| CRITICAL | Red fast blink | Alarm | Immediate action |

### 1.2 Non-Blocking Design

Traditional blocking approach (BAD):
```cpp
void blinkLed() {
    digitalWrite(LED, HIGH);
    delay(500);               // BLOCKS everything!
    digitalWrite(LED, LOW);
    delay(500);               // BLOCKS everything!
}
```

Non-blocking approach (GOOD):
```cpp
void updateLed() {
    if (millis() - lastBlink >= 500) {
        lastBlink = millis();
        ledState = !ledState;
        digitalWrite(LED, ledState);
    }
}
```

### 1.3 State Machine Concept

The AlertManager maintains state:

```
Current State: WARNING
├── LED State: BLINK_SLOW
├── Buzzer Pattern: BEEP_DOUBLE
├── Last Blink Time: 12500ms
└── Buzzer Step: 2
```

---

## Part 2: Hardware Setup (30 minutes)

### 2.1 LED Wiring Diagram

```
Arduino                    Breadboard
┌─────────┐               ┌───────────────────────┐
│      D8 ├───────────────┤─[220Ω]─┬─ GREEN LED ─┤
│         │               │        │              │
│      D9 ├───────────────┤─[220Ω]─┬─ YELLOW LED┤
│         │               │        │              │
│     D10 ├───────────────┤─[220Ω]─┬─ RED LED ──┤
│         │               │        │              │
│     D11 ├───────────────┤────────┬─ BUZZER + ─┤
│         │               │        │              │
│     GND ├───────────────┤────────┴──── GND ───┤
│         │               │                      │
│      5V ├───────────────┤──── Buzzer VCC ─────┤
└─────────┘               └───────────────────────┘
```

### 2.2 LED Polarity

LEDs are polarized:
- **Anode (+)**: Longer leg → connects to resistor → to Arduino pin
- **Cathode (-)**: Shorter leg (or flat side) → connects to GND

### 2.3 Buzzer Polarity

Active buzzers are also polarized:
- **+** marking: Connect to Arduino pin D11
- **-** marking: Connect to GND

### 2.4 Step-by-Step Wiring

1. **Power off Arduino**

2. **Insert LEDs** (long leg = anode = +)
   - Green LED anode in row 1
   - Yellow LED anode in row 5
   - Red LED anode in row 9

3. **Add resistors** (220Ω)
   - Connect from each LED anode row to Arduino pins

4. **Connect cathodes** to GND rail

5. **Insert buzzer**
   - + pin to Arduino D11
   - - pin to GND

6. **Connect GND rail** to Arduino GND

### 2.5 Verification Checklist

- [ ] Green LED on pin D8
- [ ] Yellow LED on pin D9
- [ ] Red LED on pin D10
- [ ] Buzzer + on pin D11
- [ ] All cathodes/- to GND
- [ ] Buzzer VCC to 5V (if 4-pin)
- [ ] 220Ω resistors on all LEDs

---

## Part 3: Software Configuration (20 minutes)

### 3.1 Update Lab Version

```cpp
#define LAB_VERSION 4
```

### 3.2 Review Pin Configuration

In `include/config.h`:

```cpp
#define LED_GREEN_PIN 8
#define LED_YELLOW_PIN 9
#define LED_RED_PIN 10
#define BUZZER_PIN 11
```

### 3.3 Build and Upload

```bash
pio run -e uno_r4_wifi -t upload
```

### 3.4 Self-Test Sequence

On boot, you should see/hear:
1. Green LED flash
2. Yellow LED flash
3. Red LED flash
4. Three ascending buzzer tones

```
Alert system initialized and tested
```

---

## Part 4: Understanding the AlertManager (25 minutes)

### 4.1 Library Interface

```cpp
AlertManager alertManager(LED_GREEN_PIN, LED_YELLOW_PIN,
                          LED_RED_PIN, BUZZER_PIN);

alertManager.begin();           // Initialize pins
alertManager.setAlertLevel(AlertLevel::WARNING);  // Set level
alertManager.update();          // MUST call every loop!
```

### 4.2 The update() Method

**Critical**: `alertManager.update()` must be called every loop iteration.

It handles:
- LED blinking timing
- Buzzer pattern progression
- State transitions

### 4.3 LED States

```cpp
enum class LedState : uint8_t {
    OFF,           // LED off
    ON,            // Solid on
    BLINK_SLOW,    // 1 Hz
    BLINK_FAST     // 4 Hz
};
```

### 4.4 Buzzer Patterns

```cpp
enum class BuzzerPattern : uint8_t {
    OFF,           // Silent
    BEEP_SINGLE,   // One beep
    BEEP_DOUBLE,   // Two beeps
    BEEP_TRIPLE,   // Three beeps
    ALARM          // Continuous alarm
};
```

---

## Part 5: Understanding the ComfortAnalyzer (20 minutes)

### 5.1 Comfort Zones

Based on ASHRAE Standard 55:

```cpp
Temperature comfort: 20-26°C
Humidity comfort: 30-60%
```

### 5.2 Using the Analyzer

```cpp
ComfortAnalyzer analyzer;
ComfortAnalysis result = analyzer.analyze(temperature, humidity);

Serial.println(result.recommendation);
if (result.requiresAlert) {
    alertManager.setAlertLevel(AlertLevel::CRITICAL);
}
```

### 5.3 Integration in Main Loop

```cpp
// After reading valid sensor data:
ComfortAnalysis analysis = comfortAnalyzer.analyze(temp, humid);

if (analysis.overallComfort == ComfortLevel::COMFORTABLE) {
    alertManager.setAlertLevel(AlertLevel::INFO);
} else if (analysis.overallComfort == ComfortLevel::SLIGHT_DISCOMFORT) {
    alertManager.setAlertLevel(AlertLevel::WARNING);
} else {
    alertManager.setAlertLevel(AlertLevel::CRITICAL);
}
```

---

## Part 6: Testing and Experimentation (20 minutes)

### 6.1 Observe Normal Operation

With the sensor in comfortable conditions:
- Green LED should be solid
- No buzzer sounds

### 6.2 Trigger Warning Conditions

**Exercise 6.1**: Breathe on the sensor to increase humidity.
- What LED changes?
- What sound plays?
- What recommendation appears?

### 6.3 Trigger Critical Conditions

**Exercise 6.2**: Briefly warm the sensor (hold near it, don't touch).
- What happens when temperature exceeds 32°C?

### 6.4 Simulate Sensor Failure

**Exercise 6.3**: Disconnect DHT11 data wire.
- What alert level activates?
- Why is sensor failure treated as critical?

---

## Part 7: Run the Alert Demo (10 minutes)

### 7.1 Load the Example

```bash
cp examples/04_alert_system/main.cpp src/main.cpp
pio run -e uno_r4_wifi -t upload
```

### 7.2 Demo Mode

If no sensor is detected, the example runs a demo that cycles through all alert levels every 5 seconds.

### 7.3 Observe Each Level

| Level | You Should See |
|-------|---------------|
| NONE | All LEDs off, silence |
| INFO | Green LED on, silence |
| WARNING | Yellow blinking, two beeps |
| CRITICAL | Red fast blinking, alarm sound |

---

## Discussion Questions

1. Why must `update()` be called every loop iteration?

2. What would happen if we used `delay(500)` for LED blinking instead of `millis()`?

3. How does the state machine pattern help manage complexity?

4. Why is sensor failure treated as a CRITICAL alert rather than just turning off the system?

5. How would you add a fourth LED for a new alert level?

---

## Troubleshooting

### LEDs don't light up

1. Check LED polarity (long leg to resistor)
2. Verify resistor values (220Ω, not 220kΩ)
3. Test each LED individually with direct wiring

### Buzzer doesn't sound

1. Confirm it's an ACTIVE buzzer (not passive)
2. Check polarity
3. Test with direct 5V connection

### Alert levels don't change

1. Check that sensor is working (Lab 2)
2. Verify validation is passing (Lab 3)
3. Ensure `update()` is being called

### Blinking is erratic

1. Check for `delay()` calls in your code
2. Ensure only one `update()` call per loop

---

## Submission Checklist

- [ ] All LEDs and buzzer working
- [ ] Self-test passes on startup
- [ ] Comfort-based alerts working
- [ ] Sensor failure triggers critical alert
- [ ] Demo mode observed (if applicable)
- [ ] Discussion questions answered
- [ ] Lab report completed

---

## Next Lab Preview

In Lab 05, you will:
- Set up GitHub Actions for CI/CD
- Create pull requests for code review
- Learn collaborative development workflows

**Prepare**: Create a GitHub account if you don't have one.
