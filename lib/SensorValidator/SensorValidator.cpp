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
    previousValue_ = 0.0f;
    stuckCount_ = 0;
    isFirstReading_ = true;
}

// ============================================================================
// Main Validation Method
// ============================================================================

ValidationReport SensorValidator::validate(float value) {
    ValidationReport report;
    report.originalValue = value;
    report.previousValue = previousValue_;

    // Check 1: NaN detection (sensor read failure)
    if (isNaN(value)) {
        report.result = ValidationResult::ERROR_NAN;
        report.isValid = false;
        report.errorMessage = getErrorMessage(report.result);
        return report;
    }

    // Check 2: Range validation
    if (!isInRange(value, sensorType_)) {
        report.result = ValidationResult::ERROR_OUT_OF_RANGE;
        report.isValid = false;
        report.errorMessage = getErrorMessage(report.result);
        return report;
    }

    // Check 3: Unrealistic change detection (skip for first reading)
    if (!isFirstReading_ && isUnrealisticChange(value)) {
        report.result = ValidationResult::ERROR_UNREALISTIC;
        report.isValid = false;
        report.errorMessage = getErrorMessage(report.result);
        return report;
    }

    // Check 4: Stuck sensor detection
    if (!isFirstReading_ && updateStuckDetection(value)) {
        report.result = ValidationResult::ERROR_STUCK;
        report.isValid = false;
        report.errorMessage = getErrorMessage(report.result);
        return report;
    }

    // All checks passed - update state
    previousValue_ = value;
    isFirstReading_ = false;

    report.result = ValidationResult::VALID;
    report.isValid = true;
    report.errorMessage = getErrorMessage(report.result);
    return report;
}

// ============================================================================
// Static Validation Helpers
// ============================================================================

bool SensorValidator::isNaN(float value) {
    // NaN is the only value that is not equal to itself
    return value != value;
}

bool SensorValidator::isInRange(const float value, const SensorType type) {
    return value >= getMinRange(type) && value <= getMaxRange(type);
}

float SensorValidator::getMinRange(SensorType type) {
    switch (type) {
        case SensorType::TEMPERATURE:
            return TEMP_MIN;
        case SensorType::HUMIDITY:
            return HUMIDITY_MIN;
        default:
            return 0.0f;
    }
}

float SensorValidator::getMaxRange(SensorType type) {
    switch (type) {
        case SensorType::TEMPERATURE:
            return TEMP_MAX;
        case SensorType::HUMIDITY:
            return HUMIDITY_MAX;
        default:
            return 100.0f;
    }
}

float SensorValidator::getMaxRealisticChange(SensorType type) {
    switch (type) {
        case SensorType::TEMPERATURE:
            return TEMP_MAX_CHANGE;
        case SensorType::HUMIDITY:
            return HUMIDITY_MAX_CHANGE;
        default:
            return 10.0f;
    }
}

// ============================================================================
// Private Helper Methods
// ============================================================================

bool SensorValidator::isUnrealisticChange(const float value) const {
    float diff = value - previousValue_;
    if (diff < 0) {
        diff = -diff;  // Absolute value
    }
    return diff > getMaxRealisticChange(sensorType_);
}

bool SensorValidator::updateStuckDetection(const float value) {
    // Small epsilon for floating point comparison
    constexpr float EPSILON = 0.001f;

    float diff = value - previousValue_;
    if (diff < 0) {
        diff = -diff;
    }

    if (diff < EPSILON) {
        // Value is essentially the same as previous
        stuckCount_++;
        // Trigger when we have STUCK_THRESHOLD total identical readings
        // First reading is baseline (not counted), so trigger at STUCK_THRESHOLD - 1
        if (stuckCount_ >= STUCK_THRESHOLD - 1) {
            return true;  // Sensor is stuck
        }
    } else {
        // Value changed, reset counter
        stuckCount_ = 0;
    }
    return false;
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
