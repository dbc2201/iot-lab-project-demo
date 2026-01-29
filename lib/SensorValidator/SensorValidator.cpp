/**
 * @file SensorValidator.cpp
 * @brief IOT101 Smart Classroom - Sensor Validation Implementation
 *
 * ============================================================================
 * STUDENT EXERCISE: Implement the validation logic
 * ============================================================================
 *
 * This file contains STUB implementations. Your task is to implement each
 * method to make the unit tests pass.
 *
 * Run tests with: ctest --preset=debug --output-on-failure
 *
 * TDD Workflow:
 * 1. RED: Run tests - they will FAIL (current state)
 * 2. GREEN: Implement the method to make tests PASS
 * 3. REFACTOR: Clean up your code while keeping tests green
 */

#include "SensorValidator.h"

// ============================================================================
// Constructor and Reset
// ============================================================================

SensorValidator::SensorValidator(SensorType type)
    : sensorType_(type)
    , previousValue_(0.0f)
    , stuckCount_(0)
    , isFirstReading_(true) {}

void SensorValidator::reset() {
    // TODO: Implement reset logic
    // Hint: Reset previousValue_, stuckCount_, and isFirstReading_ to initial values
}

// ============================================================================
// Main Validation Method
// ============================================================================

ValidationReport SensorValidator::validate(float value) {
    ValidationReport report;
    report.originalValue = value;
    report.previousValue = previousValue_;

    // TODO: Implement the four validation checks in order:
    //
    // Check 1: NaN detection (sensor read failure)
    // - If value is NaN, set result to ERROR_NAN and return
    //
    // Check 2: Range validation
    // - If value is outside valid range, set result to ERROR_OUT_OF_RANGE and return
    //
    // Check 3: Unrealistic change detection (skip for first reading)
    // - If change from previous value is too large, set result to ERROR_UNREALISTIC and return
    //
    // Check 4: Stuck sensor detection
    // - If sensor returns identical values too many times, set result to ERROR_STUCK and return
    //
    // If all checks pass:
    // - Update previousValue_ and isFirstReading_
    // - Set result to VALID

    // STUB: Returns default (tests will fail)
    return report;
}

// ============================================================================
// Static Validation Helpers
// ============================================================================

bool SensorValidator::isNaN(float value) {
    // TODO: Implement NaN detection
    // Hint: NaN is the only value that is not equal to itself (value != value)
    return false;  // STUB
}

bool SensorValidator::isInRange(const float value, const SensorType type) {
    // TODO: Implement range checking
    // Hint: Use getMinRange() and getMaxRange() to get bounds
    return true;  // STUB
}

float SensorValidator::getMinRange(SensorType type) {
    // TODO: Return the minimum valid value for the sensor type
    // Temperature: TEMP_MIN (-40.0f)
    // Humidity: HUMIDITY_MIN (0.0f)
    return 0.0f;  // STUB
}

float SensorValidator::getMaxRange(SensorType type) {
    // TODO: Return the maximum valid value for the sensor type
    // Temperature: TEMP_MAX (80.0f)
    // Humidity: HUMIDITY_MAX (100.0f)
    return 100.0f;  // STUB
}

float SensorValidator::getMaxRealisticChange(SensorType type) {
    // TODO: Return the maximum realistic change per reading interval
    // Temperature: TEMP_MAX_CHANGE (5.0f degrees)
    // Humidity: HUMIDITY_MAX_CHANGE (10.0f percent)
    return 10.0f;  // STUB
}

// ============================================================================
// Private Helper Methods
// ============================================================================

bool SensorValidator::isUnrealisticChange(const float value) const {
    // TODO: Check if the change from previousValue_ exceeds the maximum realistic change
    // Hint: Calculate absolute difference and compare with getMaxRealisticChange()
    return false;  // STUB
}

bool SensorValidator::updateStuckDetection(const float value) {
    // TODO: Implement stuck sensor detection
    // - If value equals previousValue_ (within epsilon), increment stuckCount_
    // - If stuckCount_ >= STUCK_THRESHOLD (10), return true (sensor is stuck)
    // - If value changed, reset stuckCount_ to 0
    return false;  // STUB
}

const char* SensorValidator::getErrorMessage(const ValidationResult result) {
    // TODO: Return appropriate error message for each result
    switch (result) {
        case ValidationResult::VALID:
            return "OK";
        case ValidationResult::ERROR_NAN:
            return "Sensor read failed (NaN)";
        case ValidationResult::ERROR_OUT_OF_RANGE:
            return "Value outside valid range";
        case ValidationResult::ERROR_UNREALISTIC:
            return "Unrealistic sudden change";
        case ValidationResult::ERROR_STUCK:
            return "Sensor appears stuck";
        default:
            return "Unknown error";
    }
}
