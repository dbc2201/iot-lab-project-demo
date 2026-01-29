/**
 * @file test_main.cpp
 * @brief Unit tests for SensorValidator library
 *
 * Tests cover:
 * - NaN detection
 * - Range validation for temperature and humidity
 * - Realistic change detection
 * - Stuck sensor detection
 * - Edge cases and boundary conditions
 */

// Include cmath FIRST to avoid conflicts with Unity's isnan/isinf macros
#include <cmath>

// Save std::isnan before any macros interfere
namespace test_helpers {
    inline bool check_isnan(float x) { return std::isnan(x); }
}

// Include Unity and immediately undefine its problematic macros
#include <unity.h>
#ifdef isnan
#undef isnan
#endif
#ifdef isinf
#undef isinf
#endif

#include "SensorValidator.h"

// ============================================================================
// Test Fixtures
// ============================================================================

SensorValidator* tempValidator;
SensorValidator* humidValidator;

void setUp() {
    tempValidator = new SensorValidator(SensorType::TEMPERATURE);
    humidValidator = new SensorValidator(SensorType::HUMIDITY);
}

void tearDown() {
    delete tempValidator;
    delete humidValidator;
}

// ============================================================================
// NaN Detection Tests
// ============================================================================

void test_nan_detection_with_nan_value() {
    float nanValue = NAN;
    ValidationReport report = tempValidator->validate(nanValue);

    TEST_ASSERT_FALSE(report.isValid);
    TEST_ASSERT_EQUAL(ValidationResult::ERROR_NAN, report.result);
}

void test_nan_detection_static_method() {
    TEST_ASSERT_TRUE(SensorValidator::isNaN(NAN));
    TEST_ASSERT_FALSE(SensorValidator::isNaN(25.0f));
    TEST_ASSERT_FALSE(SensorValidator::isNaN(0.0f));
    TEST_ASSERT_FALSE(SensorValidator::isNaN(-40.0f));
}

void test_nan_detection_preserves_original_value() {
    float nanValue = NAN;
    ValidationReport report = tempValidator->validate(nanValue);

    TEST_ASSERT_TRUE(test_helpers::check_isnan(report.originalValue));
}

// ============================================================================
// Temperature Range Validation Tests
// ============================================================================

void test_temperature_valid_range_middle() {
    ValidationReport report = tempValidator->validate(25.0f);
    TEST_ASSERT_TRUE(report.isValid);
    TEST_ASSERT_EQUAL(ValidationResult::VALID, report.result);
}

void test_temperature_valid_at_minimum() {
    ValidationReport report = tempValidator->validate(-40.0f);
    TEST_ASSERT_TRUE(report.isValid);
}

void test_temperature_valid_at_maximum() {
    ValidationReport report = tempValidator->validate(80.0f);
    TEST_ASSERT_TRUE(report.isValid);
}

void test_temperature_invalid_below_minimum() {
    ValidationReport report = tempValidator->validate(-41.0f);
    TEST_ASSERT_FALSE(report.isValid);
    TEST_ASSERT_EQUAL(ValidationResult::ERROR_OUT_OF_RANGE, report.result);
}

void test_temperature_invalid_above_maximum() {
    ValidationReport report = tempValidator->validate(81.0f);
    TEST_ASSERT_FALSE(report.isValid);
    TEST_ASSERT_EQUAL(ValidationResult::ERROR_OUT_OF_RANGE, report.result);
}

void test_temperature_valid_freezing_point() {
    ValidationReport report = tempValidator->validate(0.0f);
    TEST_ASSERT_TRUE(report.isValid);
}

void test_temperature_valid_body_temperature() {
    ValidationReport report = tempValidator->validate(37.0f);
    TEST_ASSERT_TRUE(report.isValid);
}

// ============================================================================
// Humidity Range Validation Tests
// ============================================================================

void test_humidity_valid_range_middle() {
    ValidationReport report = humidValidator->validate(50.0f);
    TEST_ASSERT_TRUE(report.isValid);
}

void test_humidity_valid_at_minimum() {
    ValidationReport report = humidValidator->validate(0.0f);
    TEST_ASSERT_TRUE(report.isValid);
}

void test_humidity_valid_at_maximum() {
    ValidationReport report = humidValidator->validate(100.0f);
    TEST_ASSERT_TRUE(report.isValid);
}

void test_humidity_invalid_below_minimum() {
    ValidationReport report = humidValidator->validate(-1.0f);
    TEST_ASSERT_FALSE(report.isValid);
    TEST_ASSERT_EQUAL(ValidationResult::ERROR_OUT_OF_RANGE, report.result);
}

void test_humidity_invalid_above_maximum() {
    ValidationReport report = humidValidator->validate(101.0f);
    TEST_ASSERT_FALSE(report.isValid);
    TEST_ASSERT_EQUAL(ValidationResult::ERROR_OUT_OF_RANGE, report.result);
}

// ============================================================================
// Static Range Helper Tests
// ============================================================================

void test_temperature_range_values() {
    TEST_ASSERT_EQUAL_FLOAT(-40.0f, SensorValidator::getMinRange(SensorType::TEMPERATURE));
    TEST_ASSERT_EQUAL_FLOAT(80.0f, SensorValidator::getMaxRange(SensorType::TEMPERATURE));
}

void test_humidity_range_values() {
    TEST_ASSERT_EQUAL_FLOAT(0.0f, SensorValidator::getMinRange(SensorType::HUMIDITY));
    TEST_ASSERT_EQUAL_FLOAT(100.0f, SensorValidator::getMaxRange(SensorType::HUMIDITY));
}

void test_is_in_range_static_method() {
    TEST_ASSERT_TRUE(SensorValidator::isInRange(25.0f, SensorType::TEMPERATURE));
    TEST_ASSERT_FALSE(SensorValidator::isInRange(100.0f, SensorType::TEMPERATURE));
    TEST_ASSERT_TRUE(SensorValidator::isInRange(50.0f, SensorType::HUMIDITY));
    TEST_ASSERT_FALSE(SensorValidator::isInRange(150.0f, SensorType::HUMIDITY));
}

// ============================================================================
// Unrealistic Change Detection Tests
// ============================================================================

void test_unrealistic_change_first_reading_always_valid() {
    // First reading should always pass (no previous to compare)
    ValidationReport report = tempValidator->validate(25.0f);
    TEST_ASSERT_TRUE(report.isValid);
}

void test_unrealistic_change_small_change_valid() {
    tempValidator->validate(25.0f);  // First reading
    ValidationReport report = tempValidator->validate(26.0f);  // +1 degree
    TEST_ASSERT_TRUE(report.isValid);
}

void test_unrealistic_change_large_jump_invalid() {
    tempValidator->validate(25.0f);  // First reading
    ValidationReport report = tempValidator->validate(35.0f);  // +10 degrees
    TEST_ASSERT_FALSE(report.isValid);
    TEST_ASSERT_EQUAL(ValidationResult::ERROR_UNREALISTIC, report.result);
}

void test_unrealistic_change_large_drop_invalid() {
    tempValidator->validate(25.0f);  // First reading
    ValidationReport report = tempValidator->validate(15.0f);  // -10 degrees
    TEST_ASSERT_FALSE(report.isValid);
    TEST_ASSERT_EQUAL(ValidationResult::ERROR_UNREALISTIC, report.result);
}

void test_unrealistic_change_at_boundary_valid() {
    tempValidator->validate(25.0f);  // First reading
    // Max change for temperature is 5 degrees
    ValidationReport report = tempValidator->validate(30.0f);  // +5 degrees (at limit)
    TEST_ASSERT_TRUE(report.isValid);
}

void test_humidity_unrealistic_change() {
    humidValidator->validate(50.0f);  // First reading
    // Max change for humidity is 10%
    ValidationReport report = humidValidator->validate(65.0f);  // +15% (over limit)
    TEST_ASSERT_FALSE(report.isValid);
    TEST_ASSERT_EQUAL(ValidationResult::ERROR_UNREALISTIC, report.result);
}

// ============================================================================
// Stuck Sensor Detection Tests
// ============================================================================

void test_stuck_sensor_not_triggered_early() {
    // Feed identical values but less than threshold
    for (int i = 0; i < 8; i++) {
        ValidationReport report = tempValidator->validate(25.0f);
        TEST_ASSERT_TRUE(report.isValid);
    }
}

void test_stuck_sensor_triggered_at_threshold() {
    // Feed identical values up to threshold (10)
    for (int i = 0; i < 9; i++) {
        tempValidator->validate(25.0f);
    }

    // 10th identical reading should trigger stuck detection
    ValidationReport report = tempValidator->validate(25.0f);
    TEST_ASSERT_FALSE(report.isValid);
    TEST_ASSERT_EQUAL(ValidationResult::ERROR_STUCK, report.result);
}

void test_stuck_sensor_reset_on_change() {
    // Build up stuck count
    for (int i = 0; i < 8; i++) {
        tempValidator->validate(25.0f);
    }

    // Change value - should reset counter
    tempValidator->validate(26.0f);

    // Now feed more identical values - should not trigger yet
    for (int i = 0; i < 8; i++) {
        ValidationReport report = tempValidator->validate(26.0f);
        TEST_ASSERT_TRUE(report.isValid);
    }
}

void test_stuck_count_accessor() {
    tempValidator->validate(25.0f);  // First
    tempValidator->validate(25.0f);  // Same
    tempValidator->validate(25.0f);  // Same

    TEST_ASSERT_EQUAL(2, tempValidator->getStuckCount());  // Count starts after first
}

// ============================================================================
// Reset Functionality Tests
// ============================================================================

void test_reset_clears_state() {
    // Build some state
    tempValidator->validate(25.0f);
    tempValidator->validate(25.0f);
    tempValidator->validate(25.0f);

    tempValidator->reset();

    TEST_ASSERT_TRUE(tempValidator->isFirstReading());
    TEST_ASSERT_EQUAL(0, tempValidator->getStuckCount());
}

void test_reset_allows_any_first_value() {
    tempValidator->validate(25.0f);
    tempValidator->reset();

    // After reset, even a large change should be valid (it's "first" reading)
    ValidationReport report = tempValidator->validate(50.0f);
    TEST_ASSERT_TRUE(report.isValid);
}

// ============================================================================
// Error Message Tests
// ============================================================================

void test_valid_error_message() {
    ValidationReport report = tempValidator->validate(25.0f);
    TEST_ASSERT_EQUAL_STRING("OK", report.errorMessage);
}

void test_nan_error_message() {
    ValidationReport report = tempValidator->validate(NAN);
    TEST_ASSERT_EQUAL_STRING("Sensor read failed (NaN)", report.errorMessage);
}

void test_out_of_range_error_message() {
    ValidationReport report = tempValidator->validate(100.0f);
    TEST_ASSERT_EQUAL_STRING("Value outside valid range", report.errorMessage);
}

// ============================================================================
// Main Test Runner
// ============================================================================

int main(int argc, char** argv) {
    UNITY_BEGIN();

    // NaN detection tests
    RUN_TEST(test_nan_detection_with_nan_value);
    RUN_TEST(test_nan_detection_static_method);
    RUN_TEST(test_nan_detection_preserves_original_value);

    // Temperature range tests
    RUN_TEST(test_temperature_valid_range_middle);
    RUN_TEST(test_temperature_valid_at_minimum);
    RUN_TEST(test_temperature_valid_at_maximum);
    RUN_TEST(test_temperature_invalid_below_minimum);
    RUN_TEST(test_temperature_invalid_above_maximum);
    RUN_TEST(test_temperature_valid_freezing_point);
    RUN_TEST(test_temperature_valid_body_temperature);

    // Humidity range tests
    RUN_TEST(test_humidity_valid_range_middle);
    RUN_TEST(test_humidity_valid_at_minimum);
    RUN_TEST(test_humidity_valid_at_maximum);
    RUN_TEST(test_humidity_invalid_below_minimum);
    RUN_TEST(test_humidity_invalid_above_maximum);

    // Static helper tests
    RUN_TEST(test_temperature_range_values);
    RUN_TEST(test_humidity_range_values);
    RUN_TEST(test_is_in_range_static_method);

    // Unrealistic change tests
    RUN_TEST(test_unrealistic_change_first_reading_always_valid);
    RUN_TEST(test_unrealistic_change_small_change_valid);
    RUN_TEST(test_unrealistic_change_large_jump_invalid);
    RUN_TEST(test_unrealistic_change_large_drop_invalid);
    RUN_TEST(test_unrealistic_change_at_boundary_valid);
    RUN_TEST(test_humidity_unrealistic_change);

    // Stuck sensor tests
    RUN_TEST(test_stuck_sensor_not_triggered_early);
    RUN_TEST(test_stuck_sensor_triggered_at_threshold);
    RUN_TEST(test_stuck_sensor_reset_on_change);
    RUN_TEST(test_stuck_count_accessor);

    // Reset tests
    RUN_TEST(test_reset_clears_state);
    RUN_TEST(test_reset_allows_any_first_value);

    // Error message tests
    RUN_TEST(test_valid_error_message);
    RUN_TEST(test_nan_error_message);
    RUN_TEST(test_out_of_range_error_message);

    return UNITY_END();
}
