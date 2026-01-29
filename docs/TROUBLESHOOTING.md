# IOT101 Smart Classroom - Troubleshooting Guide

## Common Issues and Solutions

### Build Issues

#### "Arduino.h: No such file or directory"

**Cause**: PlatformIO hasn't downloaded the Arduino framework.

**Solution**:
```bash
pio pkg install
pio run -e uno_r4_wifi
```

#### "Board not found" or "Unknown board"

**Cause**: Renesas RA platform not installed.

**Solution**:
```bash
pio pkg install -p renesas-ra
```

#### Build fails with secrets.h not found

**Cause**: Lab 6 requires WiFi credentials.

**Solution**:
1. Copy the template:
   ```bash
   cp include/secrets.h.template include/secrets.h
   ```
2. Edit `include/secrets.h` with your credentials

---

### Upload Issues

#### "Port not found" or "Access denied"

**Cause**: Serial port permission or driver issues.

**Solutions**:

**macOS**:
```bash
# Check connected devices
ls /dev/cu.usb*

# Add user to dialout group (if needed)
sudo dseditgroup -o edit -a $USER -t user dialout
```

**Linux**:
```bash
# Add user to dialout group
sudo usermod -a -G dialout $USER
# Log out and back in
```

**Windows**:
- Install Arduino IDE to get drivers
- Check Device Manager for COM port

#### "No DFU capable USB device available"

**Cause**: Board not in upload mode.

**Solution**:
1. Double-press the reset button quickly
2. The orange LED should pulse slowly
3. Upload within 8 seconds

---

### Sensor Issues

#### "Failed to read from DHT sensor!" repeatedly

**Possible Causes**:
1. Wrong wiring
2. Missing pull-up resistor
3. Wrong pin definition

**Checklist**:
- [ ] VCC connected to 5V (not 3.3V)
- [ ] GND connected to GND
- [ ] Data pin connected to D2
- [ ] 10kΩ pull-up resistor between Data and VCC
- [ ] `DHT_PIN` is 2 in config.h

#### Readings are always the same

**Cause**: Stuck sensor or wiring issue.

**Solutions**:
1. Check all connections
2. Try a different sensor
3. The SensorValidator will detect this after 10 identical readings

#### Temperature reads very high/low

**Cause**: Sensor near heat source or poor airflow.

**Solutions**:
1. Move sensor away from electronics
2. Ensure adequate ventilation
3. Validate readings against a reference thermometer

---

### WiFi Issues (Lab 6)

#### "WiFi connection failed!"

**Checklist**:
- [ ] SSID spelled correctly (case-sensitive)
- [ ] Password correct
- [ ] 2.4GHz network (Uno R4 WiFi doesn't support 5GHz)
- [ ] Router not blocking new devices

**Debug Steps**:
```cpp
// Add to setup() for more info
Serial.print("Attempting to connect to: ");
Serial.println(WIFI_SSID);
```

#### "Upload failed: Rate Limited"

**Cause**: ThingSpeak requires 15 seconds between uploads.

**Solution**: This is normal behavior. The system will retry automatically.

#### "Upload failed: HTTP Error"

**Possible Causes**:
1. Wrong API key
2. Network issues
3. ThingSpeak service down

**Debug Steps**:
1. Verify API key in secrets.h
2. Check ThingSpeak status page
3. Try the API key in a browser:
   ```
   https://api.thingspeak.com/update?api_key=YOUR_KEY&field1=25
   ```

---

### Serial Monitor Issues

#### No output in Serial Monitor

**Checklist**:
- [ ] Baud rate set to 115200
- [ ] Correct COM port selected
- [ ] Board is powered on
- [ ] USB cable supports data (not charge-only)

#### Garbled characters

**Cause**: Wrong baud rate.

**Solution**: Set baud rate to 115200 in Serial Monitor.

---

### LED/Buzzer Issues

#### LEDs not lighting up

**Checklist**:
- [ ] 220Ω resistors installed
- [ ] LED polarity correct (long leg = anode = +)
- [ ] Correct pins (8=green, 9=yellow, 10=red)
- [ ] Pin mode set to OUTPUT

#### Buzzer not sounding

**Checklist**:
- [ ] Active buzzer (not passive)
- [ ] Polarity correct
- [ ] Connected to pin 11
- [ ] Run self-test: `alertManager.selfTest()`

---

### Unit Test Issues

#### Tests fail to build

**Cause**: Native build configuration issue.

**Solution**:
```bash
# Clean and rebuild
pio run -e native -t clean
pio test -e native
```

#### "undefined reference" errors

**Cause**: Library not properly linked.

**Check**:
1. Library has `library.json`
2. `NATIVE_BUILD` guards are in place
3. Test includes correct headers

---

### CI/CD Issues

#### GitHub Actions failing

**Common Causes**:
1. secrets.h missing for Lab 6
2. platformio.ini syntax error
3. Test failures

**Check the logs**:
1. Go to Actions tab in GitHub
2. Click failed workflow
3. Expand failed step for details

---

## Debug Techniques

### Enable Debug Mode

In `platformio.ini`, change:
```ini
build_flags =
    ${env.build_flags}
    -D DEBUG_MODE
```

This enables `DEBUG_PRINT()` macros throughout the code.

### Check Memory Usage

```bash
pio run -e uno_r4_wifi -t size
```

### Serial Debug Template

Add to your code:
```cpp
void printDebugInfo() {
    Serial.println(F("=== DEBUG INFO ==="));
    Serial.print(F("Free RAM: "));
    // Arduino Uno R4 specific
    Serial.println(freeMemory());
    Serial.print(F("Uptime: "));
    Serial.println(millis() / 1000);
}
```

---

## Getting Help

1. Check this troubleshooting guide
2. Search existing GitHub issues
3. Create a new issue with:
   - Arduino board info
   - PlatformIO version
   - Complete error message
   - Steps to reproduce
