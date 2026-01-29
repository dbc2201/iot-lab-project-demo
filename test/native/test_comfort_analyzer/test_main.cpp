/**
 * @file test_main.cpp
 * @brief Unit tests for ComfortAnalyzer library
 *
 * Tests cover:
 * - Temperature zone classification
 * - Humidity zone classification
 * - Overall comfort level determination
 * - Recommendation generation
 * - Alert triggering logic
 */

#include <unity.h>
#include "ComfortAnalyzer.h"

// ============================================================================
// Test Fixtures
// ============================================================================

ComfortAnalyzer* analyzer;

void setUp() {
    analyzer = new ComfortAnalyzer();
}

void tearDown() {
    delete analyzer;
}

// ============================================================================
// Temperature Zone Classification Tests
// ============================================================================

void test_temperature_critical_cold() {
    TemperatureZone zone = analyzer->classifyTemperature(10.0f);
    TEST_ASSERT_EQUAL(TemperatureZone::CRITICAL_COLD, zone);
}

void test_temperature_too_cold() {
    TemperatureZone zone = analyzer->classifyTemperature(16.0f);
    TEST_ASSERT_EQUAL(TemperatureZone::TOO_COLD, zone);
}

void test_temperature_slightly_cool() {
    TemperatureZone zone = analyzer->classifyTemperature(19.0f);
    TEST_ASSERT_EQUAL(TemperatureZone::SLIGHTLY_COOL, zone);
}

void test_temperature_comfortable_lower_bound() {
    TemperatureZone zone = analyzer->classifyTemperature(20.0f);
    TEST_ASSERT_EQUAL(TemperatureZone::COMFORTABLE, zone);
}

void test_temperature_comfortable_middle() {
    TemperatureZone zone = analyzer->classifyTemperature(23.0f);
    TEST_ASSERT_EQUAL(TemperatureZone::COMFORTABLE, zone);
}

void test_temperature_comfortable_upper_bound() {
    TemperatureZone zone = analyzer->classifyTemperature(26.0f);
    TEST_ASSERT_EQUAL(TemperatureZone::COMFORTABLE, zone);
}

void test_temperature_slightly_warm() {
    TemperatureZone zone = analyzer->classifyTemperature(27.0f);
    TEST_ASSERT_EQUAL(TemperatureZone::SLIGHTLY_WARM, zone);
}

void test_temperature_too_hot() {
    TemperatureZone zone = analyzer->classifyTemperature(30.0f);
    TEST_ASSERT_EQUAL(TemperatureZone::TOO_HOT, zone);
}

void test_temperature_critical_hot() {
    TemperatureZone zone = analyzer->classifyTemperature(35.0f);
    TEST_ASSERT_EQUAL(TemperatureZone::CRITICAL_HOT, zone);
}

// ============================================================================
// Humidity Zone Classification Tests
// ============================================================================

void test_humidity_very_dry() {
    HumidityZone zone = analyzer->classifyHumidity(20.0f);
    TEST_ASSERT_EQUAL(HumidityZone::VERY_DRY, zone);
}

void test_humidity_dry() {
    HumidityZone zone = analyzer->classifyHumidity(27.0f);
    TEST_ASSERT_EQUAL(HumidityZone::DRY, zone);
}

void test_humidity_comfortable_lower_bound() {
    HumidityZone zone = analyzer->classifyHumidity(30.0f);
    TEST_ASSERT_EQUAL(HumidityZone::COMFORTABLE, zone);
}

void test_humidity_comfortable_middle() {
    HumidityZone zone = analyzer->classifyHumidity(45.0f);
    TEST_ASSERT_EQUAL(HumidityZone::COMFORTABLE, zone);
}

void test_humidity_comfortable_upper_bound() {
    HumidityZone zone = analyzer->classifyHumidity(60.0f);
    TEST_ASSERT_EQUAL(HumidityZone::COMFORTABLE, zone);
}

void test_humidity_humid() {
    HumidityZone zone = analyzer->classifyHumidity(65.0f);
    TEST_ASSERT_EQUAL(HumidityZone::HUMID, zone);
}

void test_humidity_very_humid() {
    HumidityZone zone = analyzer->classifyHumidity(80.0f);
    TEST_ASSERT_EQUAL(HumidityZone::VERY_HUMID, zone);
}

// ============================================================================
// Overall Comfort Analysis Tests
// ============================================================================

void test_analyze_fully_comfortable() {
    ComfortAnalysis result = analyzer->analyze(23.0f, 45.0f);

    TEST_ASSERT_EQUAL(ComfortLevel::COMFORTABLE, result.overallComfort);
    TEST_ASSERT_EQUAL(TemperatureZone::COMFORTABLE, result.tempZone);
    TEST_ASSERT_EQUAL(HumidityZone::COMFORTABLE, result.humidityZone);
    TEST_ASSERT_FALSE(result.requiresAlert);
}

void test_analyze_slight_discomfort_cool() {
    ComfortAnalysis result = analyzer->analyze(19.0f, 45.0f);

    TEST_ASSERT_EQUAL(ComfortLevel::SLIGHT_DISCOMFORT, result.overallComfort);
    TEST_ASSERT_EQUAL(TemperatureZone::SLIGHTLY_COOL, result.tempZone);
}

void test_analyze_slight_discomfort_warm() {
    ComfortAnalysis result = analyzer->analyze(27.0f, 45.0f);

    TEST_ASSERT_EQUAL(ComfortLevel::SLIGHT_DISCOMFORT, result.overallComfort);
    TEST_ASSERT_EQUAL(TemperatureZone::SLIGHTLY_WARM, result.tempZone);
}

void test_analyze_moderate_discomfort_cold() {
    ComfortAnalysis result = analyzer->analyze(16.0f, 45.0f);

    TEST_ASSERT_EQUAL(ComfortLevel::MODERATE_DISCOMFORT, result.overallComfort);
    TEST_ASSERT_EQUAL(TemperatureZone::TOO_COLD, result.tempZone);
}

void test_analyze_moderate_discomfort_hot() {
    ComfortAnalysis result = analyzer->analyze(30.0f, 45.0f);

    TEST_ASSERT_EQUAL(ComfortLevel::MODERATE_DISCOMFORT, result.overallComfort);
    TEST_ASSERT_EQUAL(TemperatureZone::TOO_HOT, result.tempZone);
}

void test_analyze_severe_discomfort_critical_cold() {
    ComfortAnalysis result = analyzer->analyze(10.0f, 45.0f);

    TEST_ASSERT_EQUAL(ComfortLevel::SEVERE_DISCOMFORT, result.overallComfort);
    TEST_ASSERT_TRUE(result.requiresAlert);
}

void test_analyze_severe_discomfort_critical_hot() {
    ComfortAnalysis result = analyzer->analyze(35.0f, 45.0f);

    TEST_ASSERT_EQUAL(ComfortLevel::SEVERE_DISCOMFORT, result.overallComfort);
    TEST_ASSERT_TRUE(result.requiresAlert);
}

void test_analyze_severe_discomfort_very_dry() {
    ComfortAnalysis result = analyzer->analyze(23.0f, 20.0f);

    TEST_ASSERT_EQUAL(ComfortLevel::SEVERE_DISCOMFORT, result.overallComfort);
    TEST_ASSERT_EQUAL(HumidityZone::VERY_DRY, result.humidityZone);
}

void test_analyze_severe_discomfort_very_humid() {
    ComfortAnalysis result = analyzer->analyze(23.0f, 80.0f);

    TEST_ASSERT_EQUAL(ComfortLevel::SEVERE_DISCOMFORT, result.overallComfort);
    TEST_ASSERT_EQUAL(HumidityZone::VERY_HUMID, result.humidityZone);
}

// ============================================================================
// Alert Logic Tests
// ============================================================================

void test_should_alert_comfortable() {
    ComfortAnalysis result = analyzer->analyze(23.0f, 45.0f);
    TEST_ASSERT_FALSE(ComfortAnalyzer::shouldAlert(result));
}

void test_should_alert_severe_discomfort() {
    ComfortAnalysis result = analyzer->analyze(10.0f, 45.0f);
    TEST_ASSERT_TRUE(ComfortAnalyzer::shouldAlert(result));
}

void test_should_alert_critical_temperature() {
    ComfortAnalysis result = analyzer->analyze(35.0f, 45.0f);
    TEST_ASSERT_TRUE(ComfortAnalyzer::shouldAlert(result));
}

// ============================================================================
// Recommendation Tests
// ============================================================================

void test_recommendation_comfortable() {
    ComfortAnalysis result = analyzer->analyze(23.0f, 45.0f);
    TEST_ASSERT_EQUAL_STRING("Conditions are comfortable", result.recommendation);
}

void test_recommendation_critical_cold() {
    ComfortAnalysis result = analyzer->analyze(10.0f, 45.0f);
    TEST_ASSERT_TRUE(result.recommendation != nullptr);
    // Should contain "heating" or "cold"
}

void test_recommendation_critical_hot() {
    ComfortAnalysis result = analyzer->analyze(35.0f, 45.0f);
    TEST_ASSERT_TRUE(result.recommendation != nullptr);
    // Should contain "cooling" or "hot"
}

// ============================================================================
// Custom Threshold Tests
// ============================================================================

void test_custom_thresholds() {
    ComfortAnalyzer customAnalyzer(18.0f, 24.0f, 40.0f, 50.0f);

    // 23 is now comfortable (within 18-24)
    TEST_ASSERT_EQUAL(TemperatureZone::COMFORTABLE,
                      customAnalyzer.classifyTemperature(23.0f));

    // 25 is now slightly warm (above 24)
    TEST_ASSERT_EQUAL(TemperatureZone::SLIGHTLY_WARM,
                      customAnalyzer.classifyTemperature(25.0f));

    // 45 is now comfortable humidity (within 40-50)
    TEST_ASSERT_EQUAL(HumidityZone::COMFORTABLE,
                      customAnalyzer.classifyHumidity(45.0f));

    // 35 is now dry (below 40)
    TEST_ASSERT_EQUAL(HumidityZone::DRY,
                      customAnalyzer.classifyHumidity(35.0f));
}

void test_threshold_getters() {
    TEST_ASSERT_EQUAL_FLOAT(20.0f, analyzer->getTempComfortMin());
    TEST_ASSERT_EQUAL_FLOAT(26.0f, analyzer->getTempComfortMax());
    TEST_ASSERT_EQUAL_FLOAT(30.0f, analyzer->getHumidComfortMin());
    TEST_ASSERT_EQUAL_FLOAT(60.0f, analyzer->getHumidComfortMax());
}

// ============================================================================
// Name Helper Tests
// ============================================================================

void test_comfort_level_names() {
    TEST_ASSERT_EQUAL_STRING("Comfortable",
        ComfortAnalyzer::getComfortLevelName(ComfortLevel::COMFORTABLE));
    TEST_ASSERT_EQUAL_STRING("Slight Discomfort",
        ComfortAnalyzer::getComfortLevelName(ComfortLevel::SLIGHT_DISCOMFORT));
    TEST_ASSERT_EQUAL_STRING("Moderate Discomfort",
        ComfortAnalyzer::getComfortLevelName(ComfortLevel::MODERATE_DISCOMFORT));
    TEST_ASSERT_EQUAL_STRING("Severe Discomfort",
        ComfortAnalyzer::getComfortLevelName(ComfortLevel::SEVERE_DISCOMFORT));
}

void test_temperature_zone_names() {
    TEST_ASSERT_EQUAL_STRING("Critical Cold",
        ComfortAnalyzer::getTemperatureZoneName(TemperatureZone::CRITICAL_COLD));
    TEST_ASSERT_EQUAL_STRING("Comfortable",
        ComfortAnalyzer::getTemperatureZoneName(TemperatureZone::COMFORTABLE));
    TEST_ASSERT_EQUAL_STRING("Critical Hot",
        ComfortAnalyzer::getTemperatureZoneName(TemperatureZone::CRITICAL_HOT));
}

void test_humidity_zone_names() {
    TEST_ASSERT_EQUAL_STRING("Very Dry",
        ComfortAnalyzer::getHumidityZoneName(HumidityZone::VERY_DRY));
    TEST_ASSERT_EQUAL_STRING("Comfortable",
        ComfortAnalyzer::getHumidityZoneName(HumidityZone::COMFORTABLE));
    TEST_ASSERT_EQUAL_STRING("Very Humid",
        ComfortAnalyzer::getHumidityZoneName(HumidityZone::VERY_HUMID));
}

// ============================================================================
// Analysis Data Preservation Tests
// ============================================================================

void test_analysis_preserves_input_values() {
    ComfortAnalysis result = analyzer->analyze(23.5f, 47.3f);

    TEST_ASSERT_EQUAL_FLOAT(23.5f, result.temperature);
    TEST_ASSERT_EQUAL_FLOAT(47.3f, result.humidity);
}

// ============================================================================
// Main Test Runner
// ============================================================================

int main(int argc, char** argv) {
    UNITY_BEGIN();

    // Temperature zone tests
    RUN_TEST(test_temperature_critical_cold);
    RUN_TEST(test_temperature_too_cold);
    RUN_TEST(test_temperature_slightly_cool);
    RUN_TEST(test_temperature_comfortable_lower_bound);
    RUN_TEST(test_temperature_comfortable_middle);
    RUN_TEST(test_temperature_comfortable_upper_bound);
    RUN_TEST(test_temperature_slightly_warm);
    RUN_TEST(test_temperature_too_hot);
    RUN_TEST(test_temperature_critical_hot);

    // Humidity zone tests
    RUN_TEST(test_humidity_very_dry);
    RUN_TEST(test_humidity_dry);
    RUN_TEST(test_humidity_comfortable_lower_bound);
    RUN_TEST(test_humidity_comfortable_middle);
    RUN_TEST(test_humidity_comfortable_upper_bound);
    RUN_TEST(test_humidity_humid);
    RUN_TEST(test_humidity_very_humid);

    // Overall comfort analysis tests
    RUN_TEST(test_analyze_fully_comfortable);
    RUN_TEST(test_analyze_slight_discomfort_cool);
    RUN_TEST(test_analyze_slight_discomfort_warm);
    RUN_TEST(test_analyze_moderate_discomfort_cold);
    RUN_TEST(test_analyze_moderate_discomfort_hot);
    RUN_TEST(test_analyze_severe_discomfort_critical_cold);
    RUN_TEST(test_analyze_severe_discomfort_critical_hot);
    RUN_TEST(test_analyze_severe_discomfort_very_dry);
    RUN_TEST(test_analyze_severe_discomfort_very_humid);

    // Alert logic tests
    RUN_TEST(test_should_alert_comfortable);
    RUN_TEST(test_should_alert_severe_discomfort);
    RUN_TEST(test_should_alert_critical_temperature);

    // Recommendation tests
    RUN_TEST(test_recommendation_comfortable);
    RUN_TEST(test_recommendation_critical_cold);
    RUN_TEST(test_recommendation_critical_hot);

    // Custom threshold tests
    RUN_TEST(test_custom_thresholds);
    RUN_TEST(test_threshold_getters);

    // Name helper tests
    RUN_TEST(test_comfort_level_names);
    RUN_TEST(test_temperature_zone_names);
    RUN_TEST(test_humidity_zone_names);

    // Data preservation tests
    RUN_TEST(test_analysis_preserves_input_values);

    return UNITY_END();
}
