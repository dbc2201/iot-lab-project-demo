# IOT101 Smart Classroom

[![CI](https://github.com/your-org/IOT101-SmartClassroom/actions/workflows/ci.yml/badge.svg)](https://github.com/your-org/IOT101-SmartClassroom/actions/workflows/ci.yml)

A complete IoT teaching project for Arduino Uno R4 WiFi featuring environmental monitoring, data validation, alert systems, and cloud connectivity.

## Overview

This project provides a 12-hour curriculum (6 labs x 2 hours) that progressively builds a smart classroom monitoring system. Students learn embedded development, sensor integration, test-driven development, and cloud IoT patterns.

## Features

- **Environmental Monitoring**: DHT11 temperature and humidity sensing
- **Data Validation**: NaN detection, range checking, stuck sensor detection
- **Comfort Analysis**: ASHRAE 55-based thermal comfort assessment
- **Alert System**: Multi-LED and buzzer notifications
- **Cloud Connectivity**: ThingSpeak integration for data logging
- **CI/CD Pipeline**: GitHub Actions for automated testing

## Quick Start

### Prerequisites

- [PlatformIO](https://platformio.org/) (VS Code extension or CLI)
- Arduino Uno R4 WiFi board
- DHT11 temperature/humidity sensor

### Installation

1. Clone the repository:
   ```bash
   git clone https://github.com/your-org/IOT101-SmartClassroom.git
   cd IOT101-SmartClassroom
   ```

2. Open in VS Code with PlatformIO extension, or use CLI:
   ```bash
   pio run -e uno_r4_wifi
   ```

3. Upload to your Arduino:
   ```bash
   pio run -e uno_r4_wifi -t upload
   ```

### Running Tests

```bash
pio test -e native
```

## Project Structure

```
IOT101-SmartClassroom/
├── src/
│   └── main.cpp              # Main application (progressive labs)
├── include/
│   ├── config.h              # Hardware pins and thresholds
│   └── secrets.h.template    # WiFi credentials template
├── lib/
│   ├── SensorValidator/      # Data validation library
│   ├── ComfortAnalyzer/      # Thermal comfort analysis
│   ├── AlertManager/         # LED/buzzer control
│   └── CloudConnector/       # WiFi and ThingSpeak
├── test/
│   └── native/               # Unit tests
├── examples/                 # Standalone example programs
├── docs/
│   ├── lab-manual/           # Detailed lab instructions
│   ├── ARCHITECTURE.md       # System design documentation
│   └── TROUBLESHOOTING.md    # Common issues and solutions
└── .github/
    └── workflows/ci.yml      # CI/CD pipeline
```

## Lab Progression

| Lab | Topic | Duration |
|-----|-------|----------|
| 1 | Environment Setup & LED Blink | 2 hours |
| 2 | Sensor Interface & Serial Output | 2 hours |
| 3 | Data Validation & Unit Testing | 2 hours |
| 4 | Alert System & State Machines | 2 hours |
| 5 | CI/CD Pipeline & Code Review | 2 hours |
| 6 | Cloud Integration & Dashboard | 2 hours |

To progress through labs, change `LAB_VERSION` in `src/main.cpp`:

```cpp
#define LAB_VERSION 1  // Change to 1-6
```

## Hardware Setup

### Required Components

- Arduino Uno R4 WiFi
- DHT11 sensor module
- 3x LEDs (green, yellow, red)
- Active buzzer
- 3x 220Ω resistors
- Breadboard and jumper wires

### Wiring Diagram

| Component | Pin |
|-----------|-----|
| DHT11 Data | D2 |
| Green LED | D8 |
| Yellow LED | D9 |
| Red LED | D10 |
| Buzzer | D11 |

## Documentation

- [Architecture Guide](docs/ARCHITECTURE.md)
- [Troubleshooting Guide](docs/TROUBLESHOOTING.md)
- [Lab Manuals](docs/lab-manual/)

## Contributing

1. Fork the repository
2. Create a feature branch (`git checkout -b feature/amazing-feature`)
3. Commit your changes (`git commit -m 'Add amazing feature'`)
4. Push to the branch (`git push origin feature/amazing-feature`)
5. Open a Pull Request

## License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.

## Acknowledgments

- ASHRAE Standard 55 for thermal comfort guidelines
- Adafruit for DHT sensor library
- ThingSpeak for IoT cloud platform
