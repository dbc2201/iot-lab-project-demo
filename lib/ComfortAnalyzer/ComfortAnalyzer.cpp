/**
 * @file ComfortAnalyzer.cpp
 * @brief IOT101 Smart Classroom - Comfort Analysis Implementation
 *
 * ============================================================================
 * STUDENT EXERCISE: Implement the comfort analysis logic
 * ============================================================================
 *
 * This file contains STUB implementations. Your task is to implement each
 * method to make the unit tests pass.
 *
 * Run tests with: ctest --preset=debug --output-on-failure
 *
 * Reference: ASHRAE Standard 55 comfort zones
 * - Comfortable temperature: 20-26°C
 * - Comfortable humidity: 30-60%
 */

#include "ComfortAnalyzer.h"

// ============================================================================
// Constructors
// ============================================================================

ComfortAnalyzer::ComfortAnalyzer()
    : tempComfortMin_(20.0f)
    , tempComfortMax_(26.0f)
    , humidComfortMin_(30.0f)
    , humidComfortMax_(60.0f) {}

ComfortAnalyzer::ComfortAnalyzer(float tempMin, float tempMax,
                                 float humidMin, float humidMax)
    : tempComfortMin_(tempMin)
    , tempComfortMax_(tempMax)
    , humidComfortMin_(humidMin)
    , humidComfortMax_(humidMax) {}

// ============================================================================
// Main Analysis Method
// ============================================================================

ComfortAnalysis ComfortAnalyzer::analyze(float temperature, float humidity) {
    ComfortAnalysis result;
    result.temperature = temperature;
    result.humidity = humidity;

    // TODO: Implement the analysis:
    // 1. Classify temperature zone using classifyTemperature()
    // 2. Classify humidity zone using classifyHumidity()
    // 3. Determine overall comfort using determineOverallComfort()
    // 4. Generate recommendation using generateRecommendation()
    // 5. Set requiresAlert using shouldAlert()

    // STUB: Returns default values (tests will fail)
    return result;
}

// ============================================================================
// Zone Classification Methods
// ============================================================================

TemperatureZone ComfortAnalyzer::classifyTemperature(float temperature) const {
    // TODO: Classify temperature into zones based on these thresholds:
    //
    // | Zone           | Condition                    |
    // |----------------|------------------------------|
    // | CRITICAL_COLD  | temperature < 15°C           |
    // | TOO_COLD       | 15°C <= temperature < 18°C   |
    // | SLIGHTLY_COOL  | 18°C <= temperature < 20°C   |
    // | COMFORTABLE    | 20°C <= temperature <= 26°C  |
    // | SLIGHTLY_WARM  | 26°C < temperature <= 28°C   |
    // | TOO_HOT        | 28°C < temperature <= 32°C   |
    // | CRITICAL_HOT   | temperature > 32°C           |
    //
    // Use the class constants: TEMP_CRITICAL_LOW (15), TEMP_WARNING_LOW (18),
    // tempComfortMin_ (20), tempComfortMax_ (26), TEMP_WARNING_HIGH (28), TEMP_CRITICAL_HIGH (32)

    return TemperatureZone::COMFORTABLE;  // STUB
}

HumidityZone ComfortAnalyzer::classifyHumidity(float humidity) const {
    // TODO: Classify humidity into zones based on these thresholds:
    //
    // | Zone        | Condition                    |
    // |-------------|------------------------------|
    // | VERY_DRY    | humidity < 25%               |
    // | DRY         | 25% <= humidity < 30%        |
    // | COMFORTABLE | 30% <= humidity <= 60%       |
    // | HUMID       | 60% < humidity <= 70%        |
    // | VERY_HUMID  | humidity > 70%               |
    //
    // Use the class constants: HUMID_VERY_DRY (25), humidComfortMin_ (30),
    // humidComfortMax_ (60), HUMID_VERY_HUMID (70)

    return HumidityZone::COMFORTABLE;  // STUB
}

// ============================================================================
// Static Name Methods (Already implemented - no changes needed)
// ============================================================================

const char* ComfortAnalyzer::getComfortLevelName(ComfortLevel level) {
    switch (level) {
        case ComfortLevel::COMFORTABLE:
            return "Comfortable";
        case ComfortLevel::SLIGHT_DISCOMFORT:
            return "Slight Discomfort";
        case ComfortLevel::MODERATE_DISCOMFORT:
            return "Moderate Discomfort";
        case ComfortLevel::SEVERE_DISCOMFORT:
            return "Severe Discomfort";
        default:
            return "Unknown";
    }
}

const char* ComfortAnalyzer::getTemperatureZoneName(TemperatureZone zone) {
    switch (zone) {
        case TemperatureZone::CRITICAL_COLD:
            return "Critical Cold";
        case TemperatureZone::TOO_COLD:
            return "Too Cold";
        case TemperatureZone::SLIGHTLY_COOL:
            return "Slightly Cool";
        case TemperatureZone::COMFORTABLE:
            return "Comfortable";
        case TemperatureZone::SLIGHTLY_WARM:
            return "Slightly Warm";
        case TemperatureZone::TOO_HOT:
            return "Too Hot";
        case TemperatureZone::CRITICAL_HOT:
            return "Critical Hot";
        default:
            return "Unknown";
    }
}

const char* ComfortAnalyzer::getHumidityZoneName(HumidityZone zone) {
    switch (zone) {
        case HumidityZone::VERY_DRY:
            return "Very Dry";
        case HumidityZone::DRY:
            return "Dry";
        case HumidityZone::COMFORTABLE:
            return "Comfortable";
        case HumidityZone::HUMID:
            return "Humid";
        case HumidityZone::VERY_HUMID:
            return "Very Humid";
        default:
            return "Unknown";
    }
}

// ============================================================================
// Alert Logic
// ============================================================================

bool ComfortAnalyzer::shouldAlert(const ComfortAnalysis& analysis) {
    // TODO: Return true if alert should be triggered
    // Alert on:
    // - Severe discomfort
    // - Critical temperature zones (CRITICAL_COLD or CRITICAL_HOT)
    return false;  // STUB
}

// ============================================================================
// Private Helper Methods
// ============================================================================

ComfortLevel ComfortAnalyzer::determineOverallComfort(TemperatureZone tempZone,
                                                      HumidityZone humidZone) const {
    // TODO: Determine overall comfort level based on both zones
    //
    // Rules:
    // 1. If BOTH temperature AND humidity are COMFORTABLE -> COMFORTABLE
    // 2. If temperature is CRITICAL_COLD/CRITICAL_HOT OR humidity is VERY_DRY/VERY_HUMID -> SEVERE_DISCOMFORT
    // 3. If temperature is TOO_COLD/TOO_HOT -> MODERATE_DISCOMFORT
    // 4. Otherwise -> SLIGHT_DISCOMFORT

    return ComfortLevel::COMFORTABLE;  // STUB
}

const char* ComfortAnalyzer::generateRecommendation(TemperatureZone tempZone,
                                                    HumidityZone humidZone) const {
    // TODO: Generate appropriate recommendation based on zones
    //
    // Priority: Temperature recommendations first, then humidity
    //
    // Temperature recommendations:
    // - CRITICAL_COLD: "URGENT: Dangerously cold - increase heating immediately"
    // - CRITICAL_HOT: "URGENT: Dangerously hot - increase cooling immediately"
    // - TOO_COLD: "Increase heating to improve comfort"
    // - TOO_HOT: "Increase cooling or ventilation"
    // - SLIGHTLY_COOL: "Consider slight heating adjustment"
    // - SLIGHTLY_WARM: "Consider slight cooling adjustment"
    //
    // If temperature is comfortable, check humidity:
    // - VERY_DRY: "Air is very dry - consider using a humidifier"
    // - VERY_HUMID: "Air is very humid - improve ventilation or use dehumidifier"
    // - DRY: "Air is slightly dry - consider humidification"
    // - HUMID: "Air is slightly humid - improve airflow"
    // - COMFORTABLE: "Conditions are comfortable"

    return "Conditions are comfortable";  // STUB
}
