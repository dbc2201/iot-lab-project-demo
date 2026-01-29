# Embedded C++ Library Ecosystem

This document introduces students to the broader ecosystem of C++ libraries commonly used in embedded and IoT development.

## Libraries Used in This Project

### 1. Unity Test Framework

**Repository**: https://github.com/ThrowTheSwitch/Unity

**Purpose**: Lightweight C unit testing framework designed for embedded systems.

**Why Unity?**
- Written in C (works with C and C++)
- Minimal memory footprint (~2KB)
- No dynamic memory allocation
- Works on any platform

**Key Macros**:
```c
TEST_ASSERT_TRUE(condition)
TEST_ASSERT_FALSE(condition)
TEST_ASSERT_EQUAL(expected, actual)
TEST_ASSERT_EQUAL_FLOAT(expected, actual)
TEST_ASSERT_EQUAL_STRING(expected, actual)
TEST_ASSERT_NULL(pointer)
TEST_ASSERT_NOT_NULL(pointer)
```

**Example**:
```cpp
#include <unity.h>

void test_addition() {
    TEST_ASSERT_EQUAL(4, 2 + 2);
}

int main() {
    UNITY_BEGIN();
    RUN_TEST(test_addition);
    return UNITY_END();
}
```

---

### 2. ArduinoJson

**Repository**: https://github.com/bblanchon/ArduinoJson

**Purpose**: Efficient JSON parsing and serialization for embedded systems.

**Why ArduinoJson?**
- Zero-copy parsing (minimal memory usage)
- No dynamic allocation mode available
- Works with Arduino and standard C++
- Excellent documentation

**Common Use Cases**:
- Parsing API responses
- Configuration files
- Data serialization for cloud upload

**Example**:
```cpp
#include <ArduinoJson.h>

// Parsing JSON
StaticJsonDocument<200> doc;
deserializeJson(doc, "{\"temp\":25.5,\"humid\":60}");
float temp = doc["temp"];

// Creating JSON
StaticJsonDocument<200> response;
response["status"] = "ok";
response["value"] = 42;
serializeJson(response, Serial);
```

**Memory Tip**: Use `StaticJsonDocument` (stack) for small documents, `DynamicJsonDocument` (heap) for larger ones.

---

### 3. Embedded Template Library (ETL)

**Repository**: https://github.com/ETLCPP/etl

**Purpose**: STL-like containers and utilities designed for embedded systems.

**Why ETL?**
- Fixed-capacity containers (no heap fragmentation)
- Deterministic memory usage
- No exceptions or RTTI required
- Drop-in replacement for many STL containers

**Key Containers**:

| ETL Container | STL Equivalent | Memory |
|---------------|----------------|--------|
| `etl::vector<T, N>` | `std::vector<T>` | Fixed N elements |
| `etl::string<N>` | `std::string` | Fixed N characters |
| `etl::queue<T, N>` | `std::queue<T>` | Fixed N elements |
| `etl::map<K, V, N>` | `std::map<K, V>` | Fixed N pairs |

**Example**:
```cpp
#include <etl/vector.h>
#include <etl/string.h>

// Fixed-size vector (max 10 readings)
etl::vector<float, 10> readings;
readings.push_back(23.5f);
readings.push_back(24.1f);

// Fixed-size string (max 32 characters)
etl::string<32> message = "Temperature: ";
message.append("25.5 C");
```

**When to Use ETL vs STL**:
- Use ETL when memory is constrained
- Use ETL when deterministic behavior is required
- Use STL on powerful boards (ESP32, Raspberry Pi) where memory is plentiful

---

## Other Notable Libraries

### Testing Alternatives

| Library | Style | Best For |
|---------|-------|----------|
| **Unity** | C-style asserts | Minimal footprint, any platform |
| **Catch2** | BDD-style, header-only | Modern C++, readable tests |
| **GoogleTest** | Full-featured | Large projects, mocking |
| **doctest** | Header-only, fast | Quick compilation |

### Communication

| Library | Purpose |
|---------|---------|
| **PubSubClient** | MQTT client for Arduino |
| **AsyncMqttClient** | Non-blocking MQTT |
| **WebSockets** | Real-time bidirectional communication |
| **HTTPClient** | HTTP requests (ESP32/8266) |

### Data & Storage

| Library | Purpose |
|---------|---------|
| **LittleFS** | Flash filesystem |
| **SPIFFS** | Legacy flash filesystem |
| **Preferences** | Key-value storage (ESP32) |
| **EEPROM** | Non-volatile storage |

### Sensors & Peripherals

| Library | Purpose |
|---------|---------|
| **Adafruit Unified Sensor** | Common sensor interface |
| **OneWire** | Dallas 1-Wire protocol |
| **Wire** | I2C communication |
| **SPI** | SPI communication |

### Real-Time Operating Systems

| Library | Purpose |
|---------|---------|
| **FreeRTOS** | Industry-standard RTOS |
| **Zephyr** | Modern embedded OS |
| **mbed OS** | ARM-focused OS |

---

## Using CMake FetchContent

This project uses CMake's `FetchContent` module to automatically download dependencies:

```cmake
include(FetchContent)

FetchContent_Declare(
    library_name
    GIT_REPOSITORY https://github.com/org/repo.git
    GIT_TAG        v1.0.0
)
FetchContent_MakeAvailable(library_name)
```

**Advantages**:
- Reproducible builds (pinned versions)
- No manual dependency management
- Works offline after first download

**Build Commands**:
```bash
# Configure (downloads dependencies)
cmake -B build -S .

# Build
cmake --build build

# Run tests
ctest --test-dir build --output-on-failure
```

---

## Package Managers for Embedded C++

### PlatformIO Library Manager

```bash
pio pkg install "bblanchon/ArduinoJson"
pio pkg install "ETLCPP/Embedded Template Library"
```

### vcpkg

```bash
vcpkg install arduinojson
vcpkg install etl
```

### Conan

```bash
conan install arduinojson/7.0.4@
```

---

## Choosing Libraries: Decision Framework

```
┌─────────────────────────────────────────┐
│         Is memory constrained?          │
└─────────────────┬───────────────────────┘
                  │
         ┌───────┴───────┐
         │               │
        YES             NO
         │               │
         ▼               ▼
    ┌─────────┐    ┌─────────┐
    │   ETL   │    │   STL   │
    │  Unity  │    │ Catch2  │
    │ Static  │    │ Dynamic │
    │ buffers │    │ alloc   │
    └─────────┘    └─────────┘
```

---

## Learning Path

1. **Beginner**: Start with Unity for testing, ArduinoJson for data
2. **Intermediate**: Add ETL for memory-safe containers
3. **Advanced**: Explore FreeRTOS for multi-tasking, advanced testing with mocks

---

## Resources

- [Awesome Embedded](https://github.com/nhivp/Awesome-Embedded) - Curated list
- [PlatformIO Libraries](https://platformio.org/lib) - Searchable library registry
- [Arduino Libraries](https://www.arduino.cc/reference/en/libraries/) - Official Arduino libraries
- [ETL Documentation](https://www.etlcpp.com/) - Comprehensive ETL docs
- [ArduinoJson Assistant](https://arduinojson.org/v7/assistant/) - Memory calculator
