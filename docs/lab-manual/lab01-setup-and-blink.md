# Lab 01: Environment Setup and LED Blink

**Duration**: 2 hours
**Difficulty**: Beginner
**Prerequisites**: Basic computer skills

---

## Learning Objectives

By the end of this lab, you will be able to:

1. Install and configure the PlatformIO development environment
2. Understand the structure of a PlatformIO project
3. Connect and program the Arduino Uno R4 WiFi
4. Write, compile, and upload a basic Arduino program
5. Use Git for version control

---

## Materials Required

| Item | Quantity |
|------|----------|
| Arduino Uno R4 WiFi | 1 |
| USB-C cable | 1 |
| Computer with VS Code | 1 |

---

## Part 1: Environment Setup (45 minutes)

### 1.1 Install Visual Studio Code

1. Download VS Code from https://code.visualstudio.com/
2. Install for your operating system
3. Launch VS Code

### 1.2 Install PlatformIO Extension

1. Click the Extensions icon (Ctrl+Shift+X)
2. Search for "PlatformIO IDE"
3. Click **Install**
4. Wait for installation to complete
5. Restart VS Code when prompted

### 1.3 Clone the Project Repository

Open a terminal and run:

```bash
git clone <repository-url>
cd IOT101-SmartClassroom
```

Then open the folder in VS Code:
- File → Open Folder → Select the cloned directory

### 1.4 Explore the Project Structure

Examine these key files:

```
IOT101-SmartClassroom/
├── platformio.ini      # Build configuration
├── src/main.cpp        # Main program
├── include/config.h    # Hardware configuration
├── lib/                # Custom libraries
└── test/               # Unit tests
```

**Exercise 1.1**: Open `platformio.ini` and identify:
- What board is the project configured for?
- What is the serial monitor baud rate?

### 1.5 Install Git (if not installed)

**Windows**: Download from https://git-scm.com/
**macOS**: `xcode-select --install`
**Linux**: `sudo apt install git`

---

## Part 2: Understanding Arduino Basics (30 minutes)

### 2.1 Arduino Program Structure

Every Arduino program has two main functions:

```cpp
void setup() {
    // Runs once when the board starts
    // Used for initialization
}

void loop() {
    // Runs repeatedly forever
    // Main program logic goes here
}
```

### 2.2 Digital Output

To control an LED:

```cpp
pinMode(13, OUTPUT);     // Configure pin 13 as output
digitalWrite(13, HIGH);  // Turn LED on
digitalWrite(13, LOW);   // Turn LED off
```

### 2.3 The Built-in LED

The Arduino Uno R4 WiFi has a built-in LED on pin 13 (also accessible as `LED_BUILTIN`).

### 2.4 Timing with millis()

For non-blocking timing:

```cpp
unsigned long lastTime = 0;

void loop() {
    unsigned long currentTime = millis();

    if (currentTime - lastTime >= 1000) {  // Every 1 second
        lastTime = currentTime;
        // Do something
    }
}
```

**Why use millis() instead of delay()?**
- `delay()` blocks all code execution
- `millis()` allows other code to run while waiting

---

## Part 3: Your First Program (30 minutes)

### 3.1 Verify Lab Version

Open `src/main.cpp` and confirm:

```cpp
#define LAB_VERSION 1
```

### 3.2 Connect Your Arduino

1. Connect the Arduino Uno R4 WiFi via USB-C
2. Wait for drivers to install (first time only)

### 3.3 Build the Project

Click the PlatformIO Build button (✓ checkmark) or:

```bash
pio run -e uno_r4_wifi
```

**Expected output**: "SUCCESS" with memory usage info

### 3.4 Upload to Arduino

Click the Upload button (→ arrow) or:

```bash
pio run -e uno_r4_wifi -t upload
```

### 3.5 Observe the Result

The built-in LED should blink at 1 Hz (1 second on, 1 second off).

### 3.6 Open Serial Monitor

Click the Serial Monitor button (plug icon) or:

```bash
pio device monitor
```

You should see:
```
================================
IOT101 Smart Classroom System
Lab Version: 1
================================
Lab 1: LED Blink Test
Built-in LED should be blinking...
Setup complete!

LED: ON
LED: OFF
LED: ON
...
```

---

## Part 4: Modify and Experiment (15 minutes)

### 4.1 Change Blink Speed

In `src/main.cpp`, find the blink interval check:

```cpp
if (currentTime - lastBlink >= 1000) {
```

Change `1000` to `500` for faster blinking, or `2000` for slower.

**Exercise 4.1**: Make the LED blink twice per second.

### 4.2 Examine the Example

Open `examples/01_blink/main.cpp` and compare it to the main program.

**Exercise 4.2**: What additional features does the example have?

---

## Part 5: Git Workflow (15 minutes)

### 5.1 Check Git Status

```bash
git status
```

You should see any modified files.

### 5.2 Create a New Branch

```bash
git checkout -b lab01-complete
```

### 5.3 Stage and Commit Changes

```bash
git add src/main.cpp
git commit -m "Lab 01: Complete LED blink exercise"
```

### 5.4 View Your Commit

```bash
git log --oneline -5
```

---

## Discussion Questions

1. Why is `millis()` preferred over `delay()` for timing in embedded systems?

2. What happens if you call `delay(5000)` in the loop? How would this affect other functionality?

3. What is the purpose of the `F()` macro in `Serial.println(F("text"))`?

4. Why do we wait for Serial with a timeout in setup()?

---

## Troubleshooting

### No output in Serial Monitor
- Check baud rate is 115200
- Try pressing the reset button on the Arduino

### Upload fails
- Check USB cable (some cables are charge-only)
- Try double-pressing the reset button before upload
- Ensure correct port is selected

### LED not blinking
- Verify `LAB_VERSION` is set to 1
- Check upload was successful
- Try resetting the board

---

## Submission Checklist

- [ ] LED blinks at specified rate
- [ ] Serial output displays correctly
- [ ] Code compiles without warnings
- [ ] Git commit created with descriptive message
- [ ] Lab report completed

---

## Next Lab Preview

In Lab 02, you will:
- Connect the DHT11 temperature/humidity sensor
- Read environmental data
- Display readings on the Serial Monitor

**Prepare**: Gather your DHT11 sensor and breadboard for next session.
