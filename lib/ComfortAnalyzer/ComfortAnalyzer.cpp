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

    // 1. Classify temperature and humidity zones
    result.tempZone = classifyTemperature(temperature);
    result.humidityZone = classifyHumidity(humidity);

    // 2. Determine overall comfort level
    result.overallComfort = determineOverallComfort(result.tempZone, result.humidityZone);

    // 3. Generate recommendation
    result.recommendation = generateRecommendation(result.tempZone, result.humidityZone);

    // 4. Set alert flag
    result.requiresAlert = shouldAlert(result);

    return result;
}

// ============================================================================
// Zone Classification Methods
// ============================================================================

TemperatureZone ComfortAnalyzer::classifyTemperature(float temperature) const {
    if (temperature < kTempCriticalLow) {
        return TemperatureZone::CRITICAL_COLD;
    }
    if (temperature < kTempWarningLow) {
        return TemperatureZone::TOO_COLD;
    }
    if (temperature < tempComfortMin_) {
        return TemperatureZone::SLIGHTLY_COOL;
    }
    if (temperature <= tempComfortMax_) {
        return TemperatureZone::COMFORTABLE;
    }
    if (temperature <= kTempWarningHigh) {
        return TemperatureZone::SLIGHTLY_WARM;
    }
    if (temperature <= kTempCriticalHigh) {
        return TemperatureZone::TOO_HOT;
    }
    return TemperatureZone::CRITICAL_HOT;
}

HumidityZone ComfortAnalyzer::classifyHumidity(float humidity) const {
    if (humidity < kHumidVeryDry) {
        return HumidityZone::VERY_DRY;
    }
    if (humidity < humidComfortMin_) {
        return HumidityZone::DRY;
    }
    if (humidity <= humidComfortMax_) {
        return HumidityZone::COMFORTABLE;
    }
    if (humidity <= kHumidVeryHumid) {
        return HumidityZone::HUMID;
    }
    return HumidityZone::VERY_HUMID;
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
    // Alert on severe discomfort
    if (analysis.overallComfort == ComfortLevel::SEVERE_DISCOMFORT) {
        return true;
    }
    // Alert on critical temperature zones
    if (analysis.tempZone == TemperatureZone::CRITICAL_COLD ||
        analysis.tempZone == TemperatureZone::CRITICAL_HOT) {
        return true;
    }
    return false;
}

// ============================================================================
// Private Helper Methods
// ============================================================================

ComfortLevel ComfortAnalyzer::determineOverallComfort(TemperatureZone tempZone,
                                                      HumidityZone humidZone) const {
    // Rule 1: Both comfortable -> COMFORTABLE
    if (tempZone == TemperatureZone::COMFORTABLE &&
        humidZone == HumidityZone::COMFORTABLE) {
        return ComfortLevel::COMFORTABLE;
    }

    // Rule 2: Critical conditions -> SEVERE_DISCOMFORT
    if (tempZone == TemperatureZone::CRITICAL_COLD ||
        tempZone == TemperatureZone::CRITICAL_HOT ||
        humidZone == HumidityZone::VERY_DRY ||
        humidZone == HumidityZone::VERY_HUMID) {
        return ComfortLevel::SEVERE_DISCOMFORT;
    }

    // Rule 3: Moderately uncomfortable temperature -> MODERATE_DISCOMFORT
    if (tempZone == TemperatureZone::TOO_COLD ||
        tempZone == TemperatureZone::TOO_HOT) {
        return ComfortLevel::MODERATE_DISCOMFORT;
    }

    // Rule 4: Otherwise -> SLIGHT_DISCOMFORT
    return ComfortLevel::SLIGHT_DISCOMFORT;
}

const char* ComfortAnalyzer::generateRecommendation(TemperatureZone tempZone,
                                                    HumidityZone humidZone) const {
    // Temperature recommendations take priority
    switch (tempZone) {
        case TemperatureZone::CRITICAL_COLD:
            return "URGENT: Dangerously cold - increase heating immediately";
        case TemperatureZone::CRITICAL_HOT:
            return "URGENT: Dangerously hot - increase cooling immediately";
        case TemperatureZone::TOO_COLD:
            return "Increase heating to improve comfort";
        case TemperatureZone::TOO_HOT:
            return "Increase cooling or ventilation";
        case TemperatureZone::SLIGHTLY_COOL:
            return "Consider slight heating adjustment";
        case TemperatureZone::SLIGHTLY_WARM:
            return "Consider slight cooling adjustment";
        case TemperatureZone::COMFORTABLE:
            // Temperature is comfortable, check humidity
            break;
    }

    // Humidity recommendations (when temperature is comfortable)
    switch (humidZone) {
        case HumidityZone::VERY_DRY:
            return "Air is very dry - consider using a humidifier";
        case HumidityZone::VERY_HUMID:
            return "Air is very humid - improve ventilation or use dehumidifier";
        case HumidityZone::DRY:
            return "Air is slightly dry - consider humidification";
        case HumidityZone::HUMID:
            return "Air is slightly humid - improve airflow";
        case HumidityZone::COMFORTABLE:
            return "Conditions are comfortable";
    }

    return "Conditions are comfortable";
}
