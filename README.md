# IOT101 Smart Classroom

[![CI](https://github.com/your-org/IOT101-SmartClassroom/actions/workflows/ci.yml/badge.svg)](https://github.com/your-org/IOT101-SmartClassroom/actions/workflows/ci.yml)

A complete IoT teaching project for Arduino Uno R4 WiFi featuring environmental monitoring, data validation, alert systems, and cloud connectivity. This project uses **Modern CMake** practices for native testing and **PlatformIO** for hardware deployment.

## Table of Contents

- [Overview](#overview)
- [Features](#features)
- [Getting Started with CLion](#getting-started-with-clion)
  - [Prerequisites](#prerequisites)
  - [Cloning the Project](#cloning-the-project)
  - [Installing Requirements](#installing-requirements)
  - [Building with CMake Presets](#building-with-cmake-presets)
  - [Running Tests (TDD Workflow)](#running-tests-tdd-workflow)
- [Project Structure](#project-structure)
- [Build Systems](#build-systems)
- [Lab Progression](#lab-progression)
- [Hardware Setup](#hardware-setup)
- [Documentation](#documentation)
- [Contributing](#contributing)
- [License](#license)

## Overview

This project provides a 12-hour curriculum (6 labs x 2 hours) that progressively builds a smart classroom monitoring system. Students learn:

- Embedded C++ development
- Sensor integration and data validation
- Test-Driven Development (TDD) with Unity framework
- Modern CMake configuration
- CI/CD pipelines with GitHub Actions
- Cloud IoT patterns with ThingSpeak

## Features

- **Environmental Monitoring**: DHT11 temperature and humidity sensing
- **Data Validation**: NaN detection, range checking, stuck sensor detection
- **Comfort Analysis**: ASHRAE 55-based thermal comfort assessment
- **Alert System**: Multi-LED and buzzer notifications
- **Cloud Connectivity**: ThingSpeak integration for data logging
- **CI/CD Pipeline**: GitHub Actions for automated testing
- **Modern CMake**: Presets, FetchContent, INTERFACE libraries, generator expressions

---

## Getting Started with CLion

### Prerequisites

Before you begin, ensure you have the following installed:

| Tool | Version | Purpose |
|------|---------|---------|
| **CLion** | 2023.3+ | IDE with CMake integration |
| **CMake** | 3.21+ | Build system (bundled with CLion) |
| **Ninja** | 1.10+ | Fast build tool (recommended) |
| **Git** | 2.30+ | Version control |
| **C++ Compiler** | GCC 11+ / Clang 14+ / MSVC 2022 | C++17 support required |

#### Optional (for hardware deployment)
| Tool | Purpose |
|------|---------|
| **PlatformIO** | Arduino deployment (VS Code extension or CLI) |
| **clang-format** | Code formatting |
| **clang-tidy** | Static analysis |
| **lcov** | Code coverage reports |

### Cloning the Project

#### Option 1: Clone via CLion (Recommended)

1. Open CLion
2. Select **File > New > Project from Version Control**
3. Enter the repository URL:
   ```
   https://github.com/your-org/IOT101-SmartClassroom.git
   ```
4. Choose your local directory (e.g., `~/CLionProjects/IOT101-SmartClassroom`)
5. Click **Clone**

#### Option 2: Clone via Terminal

```bash
# Clone the repository
git clone https://github.com/your-org/IOT101-SmartClassroom.git

# Navigate to the project
cd IOT101-SmartClassroom

# Open in CLion
clion .
```

### Installing Requirements

#### Step 1: Open CMake Settings in CLion

1. Go to **File > Settings > Build, Execution, Deployment > CMake** (or **CLion > Preferences** on macOS)
2. You should see the CMake profiles detected from `CMakePresets.json`

#### Step 2: Select a CMake Preset

CLion automatically detects presets from `CMakePresets.json`. Available presets:

| Preset | Purpose | Build Directory |
|--------|---------|-----------------|
| `debug` | Development with debug symbols | `build/debug` |
| `release` | Optimized production build | `build/release` |
| `coverage` | Debug build with coverage instrumentation | `build/coverage` |
| `ci` | CI build with strict warnings | `build/ci` |

**To configure:**
1. In CMake settings, click **+** to add a profile
2. Select **"debug"** preset from the dropdown
3. Click **Apply**

#### Step 3: Load CMake Project

1. CLion will automatically run CMake configuration
2. Watch the **CMake** tool window (bottom) for output:

```
-- Fetching Unity test framework...
-- Fetching ArduinoJson...
-- Fetching Embedded Template Library (ETL)...
-- ========================================
--  IOT101 Smart Classroom Configuration
-- ========================================
-- CMake version:       3.28.0
-- Generator:           Ninja
-- Build type:          Debug
-- C++ Standard:        17
-- Compiler:            AppleClang 15.0.0
--
-- Options:
--   BUILD_TESTING:     ON
--   FETCH_DEPENDENCIES: ON
--   ENABLE_COVERAGE:   OFF
--   ENABLE_CLANG_TIDY: OFF
--   WARNINGS_AS_ERRORS: OFF
-- ========================================
```

3. If you see errors about missing dependencies, CMake will automatically fetch them via `FetchContent`

#### Step 4: Build the Project

1. Select **Build > Build Project** (or press `Cmd+F9` / `Ctrl+F9`)
2. Or use the hammer icon in the toolbar
3. Build output appears in the **Build** tool window

### Building with CMake Presets

#### Using CLion's Built-in Preset Support

1. **View available presets**: Click the **Run Configuration** dropdown in the toolbar
2. **Select a build preset**: Choose from `debug`, `release`, `coverage`, or `ci`
3. **Build**: Press the Build button or `Cmd+F9`

#### Using Terminal (inside CLion or external)

```bash
# Configure with debug preset
cmake --preset=debug

# Build
cmake --build --preset=debug

# Or build specific target
cmake --build --preset=debug --target SensorValidator
```

### Running Tests (TDD Workflow)

This project follows **Test-Driven Development (TDD)**. Tests are written first, and implementations are developed to make them pass.

#### Step 1: Run All Tests

**Via CLion:**
1. Open **Run > Edit Configurations**
2. Click **+** > **CTest**
3. Name it "All Tests"
4. Set Working Directory to `$CMakeCurrentBuildDir$`
5. Click **Run** (green play button)

**Via Terminal:**
```bash
# Run all tests with the debug preset
ctest --preset=debug

# Run with verbose output
ctest --preset=debug --output-on-failure
```

#### Step 2: Run Specific Test Suites

```bash
# Run only sensor validation tests
ctest --preset=sensor-only

# Run only comfort analyzer tests
ctest --preset=comfort-only
```

#### Step 3: Verify Tests Fail (TDD Red Phase)

To experience the TDD workflow where tests fail initially:

1. **Create stub implementations** by replacing the method bodies with placeholder returns:

```cpp
// In lib/SensorValidator/SensorValidator.cpp
// Replace the validate() method with a stub:

ValidationReport SensorValidator::validate(float value) {
    ValidationReport report;
    // TODO: Implement validation logic
    // Students: Make this test pass!
    return report;
}
```

2. **Run tests to see failures:**

```bash
cmake --preset=debug
cmake --build --preset=debug
ctest --preset=debug --output-on-failure
```

Expected output (with stubs):
```
1/2 Test #1: SensorValidatorTests .............***Failed    0.01 sec
2/2 Test #2: ComfortAnalyzerTests .............***Failed    0.01 sec

0% tests passed, 2 tests failed out of 2
```

3. **Implement the logic** to make tests pass (TDD Green Phase)

4. **Refactor** while keeping tests green (TDD Refactor Phase)

#### Step 4: View Test Results in CLion

1. After running CTest, results appear in the **Run** tool window
2. Click on failed tests to see assertion details
3. Double-click to navigate to the failing test code

#### Test File Locations

| Test Suite | File | Tests |
|------------|------|-------|
| SensorValidatorTests | `test/native/test_sensor_validator/test_main.cpp` | 32 tests |
| ComfortAnalyzerTests | `test/native/test_comfort_analyzer/test_main.cpp` | 35 tests |

---

## Project Structure

```
IOT101-SmartClassroom/
├── CMakeLists.txt            # Modern CMake configuration
├── CMakePresets.json         # Build presets (debug/release/coverage/ci)
├── platformio.ini            # PlatformIO config for hardware
├── src/
│   └── main.cpp              # Main application (progressive labs)
├── include/
│   ├── config.h              # Hardware pins and thresholds
│   └── secrets.h.template    # WiFi credentials template
├── lib/
│   ├── SensorValidator/      # Data validation library
│   │   ├── SensorValidator.h
│   │   ├── SensorValidator.cpp
│   │   └── library.json
│   ├── ComfortAnalyzer/      # Thermal comfort analysis
│   │   ├── ComfortAnalyzer.h
│   │   ├── ComfortAnalyzer.cpp
│   │   └── library.json
│   ├── AlertManager/         # LED/buzzer control
│   │   ├── AlertManager.h
│   │   ├── AlertManager.cpp
│   │   └── library.json
│   └── CloudConnector/       # WiFi and ThingSpeak
│       ├── CloudConnector.h
│       ├── CloudConnector.cpp
│       └── library.json
├── test/
│   └── native/               # Unit tests (run on host machine)
│       ├── test_sensor_validator/
│       │   └── test_main.cpp
│       └── test_comfort_analyzer/
│           └── test_main.cpp
├── examples/                 # Standalone example programs
├── docs/
│   ├── lab-manual/           # Detailed lab instructions
│   ├── ARCHITECTURE.md       # System design documentation
│   └── TROUBLESHOOTING.md    # Common issues and solutions
└── .github/
    └── workflows/ci.yml      # CI/CD pipeline
```

---

## Build Systems

This project uses **two build systems** for different purposes:

### CMake (Native Testing)

Used for running unit tests on your development machine without hardware.

```bash
# Configure
cmake --preset=debug

# Build
cmake --build --preset=debug

# Test
ctest --preset=debug

# Format code
cmake --build --preset=debug --target format

# Check formatting
cmake --build --preset=debug --target format-check

# Static analysis (if cppcheck installed)
cmake --build --preset=debug --target cppcheck

# Coverage report (requires lcov)
cmake --preset=coverage
cmake --build --preset=coverage
ctest --preset=coverage
cmake --build --preset=coverage --target coverage
```

### PlatformIO (Hardware Deployment)

Used for building and uploading to Arduino Uno R4 WiFi.

```bash
# Build for hardware
pio run -e uno_r4_wifi

# Upload to board
pio run -e uno_r4_wifi -t upload

# Run hardware tests
pio test -e native

# Monitor serial output
pio device monitor
```

---

## Lab Progression

| Lab | Topic | Duration | Key Concepts |
|-----|-------|----------|--------------|
| 1 | Environment Setup & LED Blink | 2 hours | CLion, CMake, GPIO |
| 2 | Sensor Interface & Serial Output | 2 hours | DHT11, I2C, Serial |
| 3 | Data Validation & Unit Testing | 2 hours | TDD, Unity, Edge Cases |
| 4 | Alert System & State Machines | 2 hours | FSM, Non-blocking Code |
| 5 | CI/CD Pipeline & Code Review | 2 hours | GitHub Actions, PRs |
| 6 | Cloud Integration & Dashboard | 2 hours | WiFi, HTTP, ThingSpeak |

To progress through labs, change `LAB_VERSION` in `src/main.cpp`:

```cpp
#define LAB_VERSION 1  // Change to 1-6
```

---

## Hardware Setup

### Required Components

- Arduino Uno R4 WiFi
- DHT11 temperature/humidity sensor
- 3x LEDs (green, yellow, red)
- Active buzzer
- 3x 220 Ohm resistors
- Breadboard and jumper wires

### Wiring Diagram

| Component | Arduino Pin |
|-----------|-------------|
| DHT11 Data | D2 |
| Green LED (+) | D8 |
| Yellow LED (+) | D9 |
| Red LED (+) | D10 |
| Buzzer (+) | D11 |

All LED cathodes and buzzer ground connect to GND through 220 Ohm resistors.

---

## Documentation

- [Architecture Guide](docs/ARCHITECTURE.md) - System design and data flow
- [Troubleshooting Guide](docs/TROUBLESHOOTING.md) - Common issues and solutions
- [Lab Manuals](docs/lab-manual/) - Detailed lab instructions

---

## Quick Reference: CMake Commands

```bash
# List available presets
cmake --list-presets

# Configure with preset
cmake --preset=<preset-name>

# Build with preset
cmake --build --preset=<preset-name>

# Run tests with preset
ctest --preset=<preset-name>

# Run specific test by label
ctest --preset=debug -L sensor
ctest --preset=debug -L comfort
```

---

## Troubleshooting

### CMake not found in CLion

1. Go to **File > Settings > Build, Execution, Deployment > Toolchains**
2. Ensure CMake path is set (CLion bundles CMake)
3. Click **Detect** to auto-detect

### Tests not appearing in CLion

1. Ensure `BUILD_TESTING` is `ON` in CMake options
2. Reload CMake: **File > Reload CMake Project**
3. Check the **CMake** tool window for errors

### FetchContent fails (network issues)

If behind a proxy or firewall:
```bash
# Set FETCH_DEPENDENCIES=OFF and install manually
cmake --preset=debug -DFETCH_DEPENDENCIES=OFF
```

Then install Unity, ArduinoJson, and ETL to system paths.

### Windows-Specific Setup

CLion bundles MinGW-w64, so **no additional compiler installation is required**:

1. Open CLion and create/open the project
2. Go to **File > Settings > Build, Execution, Deployment > Toolchains**
3. Click **+** and select **MinGW** (bundled version is auto-detected)
4. Verify all tools show green checkmarks
5. Click **Apply**

For detailed instructions, see [CLion Windows Setup Guide](https://www.jetbrains.com/help/clion/quick-tutorial-on-configuring-clion-on-windows.html).

---

## CLion Tips & Productivity Features

These features from the [CLion documentation](https://www.jetbrains.com/clion/learn/) will enhance your lab experience:

### Run Individual Tests (Gutter Icons)

Instead of running all 70 tests, click the **green play icon** in the gutter next to any test function to run just that test:

```cpp
void test_nan_detection_with_nan_value() {  // <- Click play icon here
    ...
}
```

This enables faster TDD iteration - implement one method, test it, move on.

### Structure View for CMake (`Alt+7` / `Cmd+7`)

Open the **Structure** tool window to see a tree view of `CMakeLists.txt`:
- All targets (SensorValidator, ComfortAnalyzer, etc.)
- Variables and their values
- Custom targets (format, cppcheck, run_tests)

### Visual Change Markers

The editor gutter shows your modifications:
- **Blue line** = Modified line (not yet committed)
- **Green line** = New line (not yet committed)
- Click the marker to see the diff or revert

### CMake Presets Auto-Detection

CLion automatically detects `CMakePresets.json`. To select a preset:
1. Go to **File > Settings > Build, Execution, Deployment > CMake**
2. Click **+** to add a profile
3. Select **"debug"** or **"release"** from the preset dropdown
4. CLion creates matching build configurations automatically

### Visual Merge Tool for Git Conflicts

When merge conflicts occur:
1. CLion shows conflicting files in the **Git** tool window
2. Double-click a file to open the **3-way merge tool**
3. Use **Accept Yours** / **Accept Theirs** buttons or manually edit
4. Changes are highlighted with color coding

### PlatformIO Plugin (Optional)

For a unified embedded + native testing experience in one IDE:
1. Go to **File > Settings > Plugins**
2. Search for **"PlatformIO"**
3. Install and restart CLion
4. Access PlatformIO actions via **Tools > PlatformIO**

This lets you build for Arduino Uno R4 WiFi AND run native CMake tests without switching IDEs.

### Useful Keyboard Shortcuts

| Action | Windows/Linux | macOS |
|--------|---------------|-------|
| Build Project | `Ctrl+F9` | `Cmd+F9` |
| Run Tests | `Ctrl+Shift+F10` | `Ctrl+Shift+R` |
| Reload CMake | `Ctrl+Shift+O` | `Cmd+Shift+O` |
| Structure View | `Alt+7` | `Cmd+7` |
| Find Action | `Ctrl+Shift+A` | `Cmd+Shift+A` |
| Go to Test | `Ctrl+Shift+T` | `Cmd+Shift+T` |

### Further Learning

- [CLion CMake Tutorial](https://www.jetbrains.com/help/clion/quick-cmake-tutorial.html)
- [Unit Testing in CLion](https://www.jetbrains.com/help/clion/unit-testing-tutorial.html)
- [Embedded Development](https://www.jetbrains.com/help/clion/embedded-overview.html)
- [Code Inspection](https://www.jetbrains.com/help/clion/code-inspection.html)
- [Git Integration](https://www.jetbrains.com/help/clion/working-with-git-tutorial.html)

---

## Contributing

1. Fork the repository
2. Create a feature branch (`git checkout -b feature/amazing-feature`)
3. Run tests to ensure they pass (`ctest --preset=debug`)
4. Run formatting (`cmake --build --preset=debug --target format`)
5. Commit your changes (`git commit -m 'Add amazing feature'`)
6. Push to the branch (`git push origin feature/amazing-feature`)
7. Open a Pull Request

---

## License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.

---

## Acknowledgments

- [Modern CMake for C++](https://www.packtpub.com/product/modern-cmake-for-c-second-edition) by Rafal Swidzinski
- ASHRAE Standard 55 for thermal comfort guidelines
- Adafruit for DHT sensor library
- ThingSpeak for IoT cloud platform
- Unity Test Framework by ThrowTheSwitch
