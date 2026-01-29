/**
 * @file SensorValidator.cpp
 * @brief IOT101 Smart Classroom - Sensor Validation Implementation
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
    if (updateStuckDetection(value)) {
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
    const float minVal = getMinRange(type);
    const float maxVal = getMaxRange(type);
    return (value >= minVal && value <= maxVal);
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
    const float maxChange = getMaxRealisticChange(sensorType_);
    float actualChange = value - previousValue_;

    // Use absolute value without std::abs for portability
    if (actualChange < 0) {
        actualChange = -actualChange;
    }

    return actualChange > maxChange;
}

bool SensorValidator::updateStuckDetection(const float value) {
    // Compare with small epsilon for floating point comparison
    float diff = value - previousValue_;
    if (diff < 0) diff = -diff;

    if (constexpr float EPSILON = 0.001f; !isFirstReading_ && diff < EPSILON) {
        stuckCount_++;
        if (stuckCount_ >= STUCK_THRESHOLD) {
            return true;  // Sensor appears stuck
        }
    } else {
        stuckCount_ = 0;  // Reset counter on value change
    }

    return false;
}

const char* SensorValidator::getErrorMessage(const ValidationResult result) {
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
