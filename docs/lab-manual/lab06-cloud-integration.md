# Lab 06: Cloud Integration and Dashboard

**Duration**: 2 hours
**Difficulty**: Advanced
**Prerequisites**: Labs 01-05 completed, ThingSpeak account

---

## Learning Objectives

By the end of this lab, you will be able to:

1. Configure WiFi connectivity on Arduino Uno R4 WiFi
2. Set up a ThingSpeak channel for data logging
3. Upload sensor data to the cloud
4. Create visualizations and dashboards
5. Monitor IoT data remotely

---

## Materials Required

| Item | Requirement |
|------|-------------|
| Arduino Uno R4 WiFi | With all sensors from previous labs |
| WiFi Network | 2.4GHz (5GHz not supported) |
| ThingSpeak Account | Free at thingspeak.com |
| Web Browser | For dashboard |

---

## Part 1: Understanding IoT Cloud Platforms (15 minutes)

### 1.1 Why Cloud Connectivity?

| Benefit | Description |
|---------|-------------|
| Remote Monitoring | View data from anywhere |
| Data Storage | Historical records |
| Visualization | Charts and graphs |
| Alerts | Email/SMS notifications |
| Integration | Connect to other services |

### 1.2 ThingSpeak Overview

ThingSpeak is a free IoT platform that provides:
- HTTP API for data upload
- 8 fields per channel
- Built-in visualization
- MATLAB analytics (optional)
- 15-second update interval (free tier)

### 1.3 Data Flow

```
Arduino → WiFi → Internet → ThingSpeak → Dashboard
   │                              │
   └── Sensor Data ───────────────┘
```

---

## Part 2: Create ThingSpeak Channel (20 minutes)

### 2.1 Sign Up / Log In

1. Go to https://thingspeak.com
2. Create account or log in

### 2.2 Create a New Channel

1. Click **Channels** → **My Channels**
2. Click **New Channel**
3. Configure:

| Setting | Value |
|---------|-------|
| Name | Smart Classroom Monitor |
| Field 1 | Temperature (C) |
| Field 2 | Humidity (%) |
| Field 3 | Comfort Level |
| Field 4 | Alert Status |
| Description | IOT101 Lab 6 Project |

4. Scroll down and click **Save Channel**

### 2.3 Get API Keys

1. Click on your new channel
2. Click **API Keys** tab
3. Note down:
   - **Channel ID**: (number, e.g., 1234567)
   - **Write API Key**: (16 characters)

**Important**: Keep your Write API Key secret!

### 2.4 Test the API

In a browser, visit:
```
https://api.thingspeak.com/update?api_key=YOUR_KEY&field1=25
```

If successful, you'll see a number (entry ID).

---

## Part 3: Configure Arduino WiFi (25 minutes)

### 3.1 Create secrets.h

Copy the template:
```bash
cp include/secrets.h.template include/secrets.h
```

### 3.2 Edit secrets.h

```cpp
#define WIFI_SSID "YourNetworkName"
#define WIFI_PASSWORD "YourPassword"

#define THINGSPEAK_CHANNEL_ID 1234567
#define THINGSPEAK_WRITE_API_KEY "ABCD1234EFGH5678"
```

**Warning**: Never commit secrets.h to Git!

### 3.3 Verify .gitignore

Confirm `include/secrets.h` is listed in `.gitignore`.

### 3.4 Update Lab Version

```cpp
#define LAB_VERSION 6
```

### 3.5 Build and Upload

```bash
pio run -e uno_r4_wifi -t upload
```

---

## Part 4: Connect to WiFi (20 minutes)

### 4.1 Expected Startup Output

```
================================
IOT101 Smart Classroom System
Lab Version: 6
================================
DHT11 sensor initialized
Alert system initialized and tested
Initializing WiFi...
Connected! IP: 192.168.1.42
Setup complete!
```

### 4.2 Troubleshoot Connection Issues

**If connection fails**:

1. Verify SSID and password are correct
2. Ensure 2.4GHz network (Uno R4 WiFi doesn't support 5GHz)
3. Check router is not blocking new devices
4. Move closer to the router

### 4.3 Check Signal Strength

The CloudConnector reports RSSI (signal strength):
- -30 to -50 dBm: Excellent
- -50 to -70 dBm: Good
- -70 to -80 dBm: Fair
- Below -80 dBm: Poor

---

## Part 5: Upload Data to ThingSpeak (25 minutes)

### 5.1 Observe Upload Messages

```
--- Sensor Reading ---
Temperature: 23.5 C
Humidity: 47.0 %
Comfort: Comfortable
WiFi: Connected
Uploads: 0 (Failed: 0)

Data uploaded to ThingSpeak
Uploads: 1 (Failed: 0)
```

### 5.2 View Data on ThingSpeak

1. Go to your ThingSpeak channel
2. Click **Private View**
3. Watch the charts update in real-time

### 5.3 Understanding Rate Limits

ThingSpeak free tier: minimum 15 seconds between updates

If you see:
```
Upload failed: Rate Limited
```

This is normal - the system will retry on the next interval.

### 5.4 Monitor Upload Statistics

| Metric | Meaning |
|--------|---------|
| Uploads | Successful uploads |
| Failed | HTTP errors or WiFi issues |
| Success Rate | Uploads / (Uploads + Failed) |

---

## Part 6: Create Dashboard Visualizations (20 minutes)

### 6.1 Customize Charts

1. Click on a chart
2. Click the pencil (edit) icon
3. Configure:
   - Chart type (line, bar, column)
   - Color
   - Y-axis range
   - Title

### 6.2 Add Gauge Widget

1. Click **Add Widgets**
2. Select **Gauge**
3. Configure:
   - Field: Temperature
   - Min: 15
   - Max: 35
   - Zones: Green (20-26), Yellow, Red

### 6.3 Create Public View

1. Click **Sharing**
2. Enable **Share channel view with everyone**
3. Copy the public URL

### 6.4 Add Numeric Display

1. Add **Numeric Display** widget
2. Show current humidity value
3. Set decimal places to 1

---

## Part 7: Long-Term Monitoring (15 minutes)

### 7.1 Run Extended Test

Leave the system running for at least 15 minutes.

**Exercise 7.1**: Collect at least 20 data points.

### 7.2 Analyze the Data

On ThingSpeak:
1. Click **Data Import/Export**
2. Click **Download** to get CSV file

### 7.3 Examine Patterns

| Question | Your Answer |
|----------|-------------|
| Average temperature | |
| Temperature range | |
| Any anomalies? | |
| Upload success rate | |

### 7.4 Export and Archive

1. Download your channel data as CSV
2. Save for your lab report

---

## Part 8: Advanced Features (Optional)

### 8.1 ThingSpeak Alerts

1. Go to **Apps** → **React**
2. Create new React
3. Set condition: "If Temperature > 30"
4. Set action: "ThingHTTP" or "Email"

### 8.2 MATLAB Visualization

1. Go to **Apps** → **MATLAB Visualization**
2. Use template: "2D Line plot"
3. Customize the script:

```matlab
data = thingSpeakRead(CHANNEL_ID, 'NumPoints', 50);
plot(data(:,1), 'LineWidth', 2);
title('Temperature Over Time');
xlabel('Reading');
ylabel('Temperature (°C)');
```

### 8.3 Share Your Dashboard

Share your public channel URL with classmates or instructors.

---

## Discussion Questions

1. Why is the 15-second rate limit important for a free service?

2. What would you do if the WiFi connection drops during operation?

3. How would you handle secrets in a production IoT device?

4. What are the privacy implications of cloud-connected classroom sensors?

5. How would you extend this system for a multi-room building?

---

## Troubleshooting

### WiFi connects but no uploads

1. Verify API key is correct
2. Check ThingSpeak channel is active
3. Test API key in browser first

### "HTTP Error" on upload

1. Check internet connectivity
2. Verify ThingSpeak is not down
3. Try manual API call in browser

### Data appears delayed

1. ThingSpeak free tier has some latency
2. Check your upload interval
3. Refresh the page

### Channel shows no data

1. Verify correct Channel ID in secrets.h
2. Check that Write API Key matches
3. Confirm data appears in "Latest" feed

---

## Final Project Ideas

### Extension 1: Multi-Sensor Network
- Add multiple Arduinos
- Each reports to different channel fields
- Create comparison dashboard

### Extension 2: Alert System
- Configure ThingSpeak React for alerts
- Send email when temperature exceeds threshold
- Log alert events

### Extension 3: Historical Analysis
- Export data weekly
- Create Excel/Python analysis
- Identify patterns over time

---

## Submission Checklist

- [ ] ThingSpeak channel created
- [ ] WiFi connection working
- [ ] Data uploading successfully
- [ ] Dashboard customized with visualizations
- [ ] At least 20 data points collected
- [ ] Data exported as CSV
- [ ] Discussion questions answered
- [ ] Lab report completed

---

## Course Completion

Congratulations! You have completed all 6 labs of IOT101 Smart Classroom.

### Skills Acquired

1. ✅ PlatformIO development environment
2. ✅ Arduino programming
3. ✅ Sensor integration (DHT11)
4. ✅ Data validation and quality
5. ✅ Unit testing with TDD
6. ✅ State machine design
7. ✅ LED and buzzer control
8. ✅ CI/CD with GitHub Actions
9. ✅ Code review process
10. ✅ Cloud IoT integration
11. ✅ Dashboard creation

### Next Steps

- Explore other sensors (light, motion, CO2)
- Try different cloud platforms (AWS IoT, Azure)
- Add mobile app integration
- Implement data analytics
- Build your own IoT project!
