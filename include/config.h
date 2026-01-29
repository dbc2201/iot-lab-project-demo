/**
 * @file config.h
 * @brief IOT101 Smart Classroom - Hardware Configuration and Constants
 *
 * This file contains all hardware pin definitions, sensor thresholds,
 * timing constants, and utility macros for the Smart Classroom project.
 *
 * @note Students should review these values but avoid modifying them
 *       unless specifically instructed in a lab exercise.
 */

#ifndef IOT101_CONFIG_H
#define IOT101_CONFIG_H

// ============================================================================
// Hardware Pin Definitions
// ============================================================================

/**
 * @defgroup Pins Hardware Pin Assignments
 * @brief Arduino Uno R4 WiFi pin configuration
 * @{
 */

// DHT11 Temperature/Humidity Sensor
#define DHT_PIN 2           ///< Digital pin for DHT11 data line
#define DHT_TYPE DHT11      ///< Sensor type (DHT11 or DHT22)

// Status LEDs
#define LED_GREEN_PIN 8     ///< Green LED - Normal/OK status
#define LED_YELLOW_PIN 9    ///< Yellow LED - Warning status
#define LED_RED_PIN 10      ///< Red LED - Alert/Error status
#define LED_BUILTIN_PIN 13  ///< Built-in LED for basic testing

// Buzzer
#define BUZZER_PIN 11       ///< Active buzzer for audio alerts

/** @} */

// ============================================================================
// Sensor Thresholds and Comfort Zones
// ============================================================================

/**
 * @defgroup Thresholds Sensor Thresholds
 * @brief Valid ranges and comfort zone definitions
 * @{
 */

// Temperature Thresholds (Celsius)
#define TEMP_MIN_VALID -40.0f       ///< DHT11 minimum valid reading
#define TEMP_MAX_VALID 80.0f        ///< DHT11 maximum valid reading
#define TEMP_COMFORT_MIN 20.0f      ///< Lower bound of comfort zone
#define TEMP_COMFORT_MAX 26.0f      ///< Upper bound of comfort zone
#define TEMP_WARNING_LOW 18.0f      ///< Temperature warning (too cold)
#define TEMP_WARNING_HIGH 28.0f     ///< Temperature warning (too hot)
#define TEMP_CRITICAL_LOW 15.0f     ///< Critical low temperature
#define TEMP_CRITICAL_HIGH 32.0f    ///< Critical high temperature

// Humidity Thresholds (Percentage)
#define HUMIDITY_MIN_VALID 0.0f     ///< Minimum valid humidity
#define HUMIDITY_MAX_VALID 100.0f   ///< Maximum valid humidity
#define HUMIDITY_COMFORT_MIN 30.0f  ///< Lower bound of comfort zone
#define HUMIDITY_COMFORT_MAX 60.0f  ///< Upper bound of comfort zone
#define HUMIDITY_WARNING_LOW 25.0f  ///< Humidity warning (too dry)
#define HUMIDITY_WARNING_HIGH 70.0f ///< Humidity warning (too humid)

/** @} */

// ============================================================================
// Timing Constants
// ============================================================================

/**
 * @defgroup Timing Timing Constants
 * @brief Intervals and delays for various operations
 * @{
 */

// Sensor Reading Intervals (milliseconds)
#define SENSOR_READ_INTERVAL 2000   ///< DHT11 minimum read interval
#define DISPLAY_UPDATE_INTERVAL 1000 ///< Serial display update rate

// Alert Timing (milliseconds)
#define BUZZER_SHORT_BEEP 100       ///< Short beep duration
#define BUZZER_LONG_BEEP 500        ///< Long beep duration
#define BUZZER_PAUSE 200            ///< Pause between beeps
#define LED_BLINK_FAST 250          ///< Fast blink interval
#define LED_BLINK_SLOW 1000         ///< Slow blink interval

// Cloud Upload Intervals (milliseconds)
#define CLOUD_UPLOAD_INTERVAL 15000 ///< ThingSpeak minimum interval
#define WIFI_CONNECT_TIMEOUT 30000  ///< WiFi connection timeout
#define HTTP_TIMEOUT 10000          ///< HTTP request timeout

// Stuck Sensor Detection
#define STUCK_DETECTION_COUNT 10    ///< Consecutive identical readings for stuck detection

/** @} */

// ============================================================================
// Cloud Configuration
// ============================================================================

/**
 * @defgroup Cloud Cloud Configuration
 * @brief ThingSpeak and network settings
 * @{
 */

#define THINGSPEAK_HOST "api.thingspeak.com"
#define THINGSPEAK_PORT 80
#define THINGSPEAK_UPDATE_PATH "/update"

// ThingSpeak Field Mapping
#define FIELD_TEMPERATURE 1
#define FIELD_HUMIDITY 2
#define FIELD_COMFORT_LEVEL 3
#define FIELD_ALERT_STATUS 4

/** @} */

// ============================================================================
// Debug and Development
// ============================================================================

/**
 * @defgroup Debug Debug Configuration
 * @brief Debug output and development helpers
 * @{
 */

#ifdef DEBUG_MODE
    #define DEBUG_PRINT(x) Serial.print(x)
    #define DEBUG_PRINTLN(x) Serial.println(x)
    #define DEBUG_PRINTF(fmt, ...) Serial.printf(fmt, ##__VA_ARGS__)
#else
    #define DEBUG_PRINT(x)
    #define DEBUG_PRINTLN(x)
    #define DEBUG_PRINTF(fmt, ...)
#endif

/** @} */

// ============================================================================
// Utility Macros
// ============================================================================

/**
 * @defgroup Utilities Utility Macros
 * @brief Helper macros for common operations
 * @{
 */

/// Array size calculation
#define ARRAY_SIZE(arr) (sizeof(arr) / sizeof((arr)[0]))

/// Constrain value to range
#define CONSTRAIN(val, min, max) ((val) < (min) ? (min) : ((val) > (max) ? (max) : (val)))

/// Map value from one range to another
#define MAP(x, in_min, in_max, out_min, out_max) \
    (((x) - (in_min)) * ((out_max) - (out_min)) / ((in_max) - (in_min)) + (out_min))

/** @} */

// ============================================================================
// Version Information
// ============================================================================

#ifndef PROJECT_VERSION
    #define PROJECT_VERSION "1.0.0"
#endif

#ifndef PROJECT_NAME
    #define PROJECT_NAME "IOT101-SmartClassroom"
#endif

#endif  // IOT101_CONFIG_H
