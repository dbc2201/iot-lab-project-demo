/**
 * @file SensorValidator.h
 * @brief IOT101 Smart Classroom - Sensor Data Validation Library
 *
 * Provides validation functions for DHT11 sensor readings including:
 * - NaN detection for failed sensor reads
 * - Range validation against physical sensor limits
 * - Realistic change detection (sudden impossible jumps)
 * - Stuck sensor detection (repeated identical values)
 *
 * @author IOT101 Course Staff
 * @version 1.0.0
 */

#ifndef SENSOR_VALIDATOR_H
#define SENSOR_VALIDATOR_H

#ifndef NATIVE_BUILD
    #include <Arduino.h>
#else
    #include <cmath>
    #include <cstdint>
    #define isnan(x) std::isnan(x)
#endif

// ============================================================================
// Enums and Type Definitions
// ============================================================================

/**
 * @brief Validation result codes
 *
 * These codes indicate the outcome of sensor value validation.
 * Multiple issues may exist, but only the first detected is returned.
 */
enum class ValidationResult : uint8_t {
    VALID = 0,           ///< Value passed all validation checks
    ERROR_NAN,           ///< Value is NaN (sensor read failure)
    ERROR_OUT_OF_RANGE,  ///< Value outside physical sensor limits
    ERROR_UNREALISTIC,   ///< Change from previous value too large
    ERROR_STUCK          ///< Sensor returning identical values (possible failure)
};

/**
 * @brief Sensor type identifier
 *
 * Used to apply appropriate validation ranges for different sensor types.
 */
enum class SensorType : uint8_t {
    TEMPERATURE,  ///< Temperature sensor (DHT11: -40 to 80°C)
    HUMIDITY      ///< Humidity sensor (DHT11: 0 to 100%)
};

/**
 * @brief Complete validation report for a sensor reading
 */
struct ValidationReport {
    ValidationResult result;     ///< Overall validation result
    float originalValue;         ///< The value that was validated
    float previousValue;         ///< Previous reading for comparison
    bool isValid;                ///< Quick validity check (true if VALID)
    const char* errorMessage;    ///< Human-readable error description

    ValidationReport()
        : result(ValidationResult::VALID)
        , originalValue(0.0f)
        , previousValue(0.0f)
        , isValid(true)
        , errorMessage("OK") {}
};

// ============================================================================
// SensorValidator Class
// ============================================================================

/**
 * @class SensorValidator
 * @brief Validates sensor readings for data quality
 *
 * This class provides comprehensive validation for sensor data,
 * detecting common failure modes like NaN values, out-of-range readings,
 * unrealistic sudden changes, and stuck sensors.
 *
 * @par Example Usage:
 * @code
 * SensorValidator tempValidator(SensorType::TEMPERATURE);
 *
 * float reading = dht.readTemperature();
 * ValidationReport report = tempValidator.validate(reading);
 *
 * if (report.isValid) {
 *     // Use the reading
 * } else {
 *     Serial.println(report.errorMessage);
 * }
 * @endcode
 */
class SensorValidator {
public:
    /**
     * @brief Construct a validator for a specific sensor type
     * @param type The type of sensor being validated
     */
    explicit SensorValidator(SensorType type);

    /**
     * @brief Validate a sensor reading
     * @param value The sensor reading to validate
     * @return ValidationReport with results and error details
     */
    ValidationReport validate(float value);

    /**
     * @brief Reset the validator state
     *
     * Clears the previous value and stuck counter.
     * Call this when restarting sensor monitoring.
     */
    void reset();

    /**
     * @brief Check if a value is NaN
     * @param value The value to check
     * @return true if value is NaN
     */
    static bool isNaN(float value);

    /**
     * @brief Check if value is within valid range for sensor type
     * @param value The value to check
     * @param type The sensor type
     * @return true if within valid range
     */
    static bool isInRange(float value, SensorType type);

    /**
     * @brief Get the minimum valid value for a sensor type
     * @param type The sensor type
     * @return Minimum valid value
     */
    static float getMinRange(SensorType type);

    /**
     * @brief Get the maximum valid value for a sensor type
     * @param type The sensor type
     * @return Maximum valid value
     */
    static float getMaxRange(SensorType type);

    /**
     * @brief Get the maximum realistic change between readings
     * @param type The sensor type
     * @return Maximum realistic change per reading interval
     */
    static float getMaxRealisticChange(SensorType type);

    /**
     * @brief Get current stuck counter value
     * @return Number of consecutive identical readings
     */
    uint8_t getStuckCount() const { return stuckCount_; }

    /**
     * @brief Get the previous validated value
     * @return Previous reading value
     */
    float getPreviousValue() const { return previousValue_; }

    /**
     * @brief Check if this is the first reading
     * @return true if no valid readings have been processed yet
     */
    bool isFirstReading() const { return isFirstReading_; }

private:
    SensorType sensorType_;      ///< Type of sensor being validated
    float previousValue_;        ///< Last valid reading
    uint8_t stuckCount_;         ///< Consecutive identical readings
    bool isFirstReading_;        ///< First reading flag

    static constexpr uint8_t STUCK_THRESHOLD = 10;  ///< Readings before stuck detection

    // Sensor-specific limits
    static constexpr float TEMP_MIN = -40.0f;
    static constexpr float TEMP_MAX = 80.0f;
    static constexpr float TEMP_MAX_CHANGE = 5.0f;  // Max degrees per reading interval

    static constexpr float HUMIDITY_MIN = 0.0f;
    static constexpr float HUMIDITY_MAX = 100.0f;
    static constexpr float HUMIDITY_MAX_CHANGE = 10.0f;  // Max % per reading interval

    /**
     * @brief Check for unrealistic sudden changes
     * @param value Current reading
     * @return true if change is unrealistic
     */
    bool isUnrealisticChange(float value) const;

    /**
     * @brief Update stuck detection counter
     * @param value Current reading
     * @return true if sensor appears stuck
     */
    bool updateStuckDetection(float value);

    /**
     * @brief Get error message for validation result
     * @param result The validation result
     * @return Human-readable error message
     */
    static const char* getErrorMessage(ValidationResult result);
};

#endif  // SENSOR_VALIDATOR_H
