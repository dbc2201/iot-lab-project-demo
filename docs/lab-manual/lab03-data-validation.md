# Lab 03: Data Validation and Unit Testing

**Duration**: 2 hours
**Difficulty**: Intermediate
**Prerequisites**: Labs 01-02 completed

---

## Learning Objectives

By the end of this lab, you will be able to:

1. Understand why data validation is critical in IoT systems
2. Use the SensorValidator library for data quality checks
3. Write and run unit tests with PlatformIO
4. Apply test-driven development (TDD) principles
5. Interpret validation error messages

---

## Materials Required

| Item | Quantity | Notes |
|------|----------|-------|
| Arduino Uno R4 WiFi | 1 | With DHT11 from Lab 02 |
| Computer | 1 | For unit testing |

---

## Part 1: Why Validate Sensor Data? (20 minutes)

### 1.1 Real-World Sensor Failures

Sensors can fail in many ways:

| Failure Mode | Symptom | Cause |
|--------------|---------|-------|
| Read Failure | NaN values | Disconnection, timing |
| Drift | Gradual offset | Aging, calibration |
| Stuck | Same value repeated | Hardware failure |
| Spike | Sudden extreme value | Electrical noise |

### 1.2 Consequences of Bad Data

Without validation:
- False alarms triggered
- Incorrect decisions made
- User loses trust in system
- Cloud data corrupted

### 1.3 Validation Strategies

The SensorValidator implements four checks:

1. **NaN Detection**: Catches read failures immediately
2. **Range Validation**: Ensures physically possible values
3. **Realistic Change**: Flags impossible sudden jumps
4. **Stuck Detection**: Identifies frozen sensors

---

## Part 2: Understanding the SensorValidator Library (25 minutes)

### 2.1 Open the Library Header

Review `lib/SensorValidator/SensorValidator.h`:

```cpp
enum class ValidationResult : uint8_t {
    VALID = 0,
    ERROR_NAN,
    ERROR_OUT_OF_RANGE,
    ERROR_UNREALISTIC,
    ERROR_STUCK
};
```

### 2.2 Key Methods

```cpp
// Create a validator
SensorValidator validator(SensorType::TEMPERATURE);

// Validate a reading
ValidationReport report = validator.validate(25.0f);

// Check result
if (report.isValid) {
    // Use the value
} else {
    Serial.println(report.errorMessage);
}
```

### 2.3 ValidationReport Structure

```cpp
struct ValidationReport {
    ValidationResult result;    // The specific result
    float originalValue;        // Value that was checked
    float previousValue;        // Previous reading
    bool isValid;               // Quick check
    const char* errorMessage;   // Human-readable message
};
```

**Exercise 2.1**: What error message is returned for `ERROR_STUCK`?

---

## Part 3: Running Unit Tests (30 minutes)

### 3.1 Understanding Native Testing

Unit tests run on your computer (not the Arduino) for:
- Fast feedback (no upload needed)
- No hardware required
- Automated in CI/CD

### 3.2 Run the SensorValidator Tests

```bash
pio test -e native
```

**Expected Output**:
```
test/native/test_sensor_validator/test_main.cpp:39:test_nan_detection_with_nan_value    [PASSED]
test/native/test_sensor_validator/test_main.cpp:46:test_nan_detection_static_method      [PASSED]
...
-----------------------
22 Tests 0 Failures 0 Ignored
```

### 3.3 Examine the Test Code

Open `test/native/test_sensor_validator/test_main.cpp`:

```cpp
void test_nan_detection_with_nan_value() {
    float nanValue = NAN;
    ValidationReport report = tempValidator->validate(nanValue);

    TEST_ASSERT_FALSE(report.isValid);
    TEST_ASSERT_EQUAL(ValidationResult::ERROR_NAN, report.result);
}
```

### 3.4 Unity Test Framework Basics

| Macro | Purpose |
|-------|---------|
| `TEST_ASSERT_TRUE(x)` | x must be true |
| `TEST_ASSERT_FALSE(x)` | x must be false |
| `TEST_ASSERT_EQUAL(a, b)` | a must equal b |
| `TEST_ASSERT_EQUAL_FLOAT(a, b)` | Floats equal (with tolerance) |
| `TEST_ASSERT_EQUAL_STRING(a, b)` | Strings equal |

**Exercise 3.1**: Find the test for stuck sensor detection. How many identical readings trigger it?

---

## Part 4: Test-Driven Development (TDD) (25 minutes)

### 4.1 The TDD Cycle

```
1. RED:   Write a failing test
2. GREEN: Write minimal code to pass
3. REFACTOR: Clean up the code
```

### 4.2 Practice: Add a New Test

Let's add a test for humidity validation:

1. Open `test/native/test_sensor_validator/test_main.cpp`

2. Add this test function:

```cpp
void test_humidity_at_50_percent_valid() {
    ValidationReport report = humidValidator->validate(50.0f);
    TEST_ASSERT_TRUE(report.isValid);
    TEST_ASSERT_EQUAL_FLOAT(50.0f, report.originalValue);
}
```

3. Add to main():
```cpp
RUN_TEST(test_humidity_at_50_percent_valid);
```

4. Run tests:
```bash
pio test -e native
```

### 4.3 Write Your Own Test

**Exercise 4.1**: Write a test that verifies:
- Temperature of -50°C is invalid (out of range)
- The error message contains "range"

Hint:
```cpp
void test_temperature_minus_50_invalid() {
    ValidationReport report = tempValidator->validate(-50.0f);
    // Your assertions here
}
```

---

## Part 5: Integrate Validation in Main Program (20 minutes)

### 5.1 Update Lab Version

```cpp
#define LAB_VERSION 3
```

### 5.2 Build and Upload

```bash
pio run -e uno_r4_wifi -t upload
```

### 5.3 Observe Validation in Action

With Lab 3, the output includes validation:

```
--- Sensor Reading ---
Temperature: 23.5 C
Humidity: 47.0 %

Validation:
  Temperature: VALID
  Humidity: VALID
```

### 5.4 Trigger Validation Errors

**Exercise 5.1**: Disconnect the DHT11 sensor while running. What error appears?

**Exercise 5.2**: Reconnect and observe how the validator recovers.

---

## Part 6: Run the Validation Demo Example (15 minutes)

### 6.1 Load the Example

```bash
cp examples/03_validation_demo/main.cpp src/main.cpp
pio run -e uno_r4_wifi -t upload
```

### 6.2 Observe the Output

```
=====================================
Example 03: Sensor Validation Demo
=====================================

Validation Configuration:
  Temperature range: -40 to 80 C
  Humidity range: 0 to 100 %
  Max temp change: 5 C/reading
  Max humidity change: 10 %/reading

--- Validation Check ---
Temperature: 23.5 [VALID]
Humidity: 47.0 [VALID]
Validator State:
  Temp stuck count: 0
  Humid stuck count: 1
Statistics:
  Valid: 1, Invalid: 0 (100.0% success rate)
```

### 6.3 Monitor Stuck Counter

Watch the "stuck count" as identical values are read. It should increment.

**Question**: How would you test the stuck detection on real hardware?

---

## Discussion Questions

1. Why is the stuck detection threshold set to 10 readings, not 5 or 50?

2. The unrealistic change limit is 5°C per reading. Is this appropriate for a classroom? Why?

3. How would validation differ for an outdoor weather station vs. a classroom?

4. What's the advantage of testing on native vs. hardware?

5. If a test fails, what's the systematic process to debug it?

---

## Troubleshooting

### Tests don't compile

```bash
# Clean and retry
pio run -e native -t clean
pio test -e native
```

### "unity.h not found"

```bash
pio pkg install
```

### Test passes locally but fails in CI

- Check for timing-dependent tests
- Ensure no hardware dependencies in native tests
- Verify `NATIVE_BUILD` guards are in place

---

## Submission Checklist

- [ ] All existing unit tests pass
- [ ] One new test written and passing
- [ ] Lab 3 version runs on hardware
- [ ] Validation errors observed and documented
- [ ] Discussion questions answered
- [ ] Lab report completed

---

## Next Lab Preview

In Lab 04, you will:
- Add LED indicators for status
- Implement buzzer alerts
- Learn state machine patterns

**Prepare**: Gather 3 LEDs (green, yellow, red), resistors, and an active buzzer.
