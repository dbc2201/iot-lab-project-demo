/**
 * @file ComfortAnalyzer.cpp
 * @brief IOT101 Smart Classroom - Comfort Analysis Implementation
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

    // Classify each parameter
    result.tempZone = classifyTemperature(temperature);
    result.humidityZone = classifyHumidity(humidity);

    // Determine overall comfort
    result.overallComfort = determineOverallComfort(result.tempZone, result.humidityZone);

    // Generate recommendation
    result.recommendation = generateRecommendation(result.tempZone, result.humidityZone);

    // Determine if alert is needed
    result.requiresAlert = shouldAlert(result);

    return result;
}

// ============================================================================
// Zone Classification Methods
// ============================================================================

TemperatureZone ComfortAnalyzer::classifyTemperature(float temperature) const {
    if (temperature < TEMP_CRITICAL_LOW) {
        return TemperatureZone::CRITICAL_COLD;
    } else if (temperature < TEMP_WARNING_LOW) {
        return TemperatureZone::TOO_COLD;
    } else if (temperature < tempComfortMin_) {
        return TemperatureZone::SLIGHTLY_COOL;
    } else if (temperature <= tempComfortMax_) {
        return TemperatureZone::COMFORTABLE;
    } else if (temperature <= TEMP_WARNING_HIGH) {
        return TemperatureZone::SLIGHTLY_WARM;
    } else if (temperature <= TEMP_CRITICAL_HIGH) {
        return TemperatureZone::TOO_HOT;
    } else {
        return TemperatureZone::CRITICAL_HOT;
    }
}

HumidityZone ComfortAnalyzer::classifyHumidity(float humidity) const {
    if (humidity < HUMID_VERY_DRY) {
        return HumidityZone::VERY_DRY;
    } else if (humidity < humidComfortMin_) {
        return HumidityZone::DRY;
    } else if (humidity <= humidComfortMax_) {
        return HumidityZone::COMFORTABLE;
    } else if (humidity <= HUMID_VERY_HUMID) {
        return HumidityZone::HUMID;
    } else {
        return HumidityZone::VERY_HUMID;
    }
}

// ============================================================================
// Static Name Methods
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
    // Alert on severe discomfort or critical conditions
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
    // Both comfortable = comfortable
    if (tempZone == TemperatureZone::COMFORTABLE &&
        humidZone == HumidityZone::COMFORTABLE) {
        return ComfortLevel::COMFORTABLE;
    }

    // Critical conditions = severe discomfort
    if (tempZone == TemperatureZone::CRITICAL_COLD ||
        tempZone == TemperatureZone::CRITICAL_HOT ||
        humidZone == HumidityZone::VERY_DRY ||
        humidZone == HumidityZone::VERY_HUMID) {
        return ComfortLevel::SEVERE_DISCOMFORT;
    }

    // Significant deviation = moderate discomfort
    if (tempZone == TemperatureZone::TOO_COLD ||
        tempZone == TemperatureZone::TOO_HOT) {
        return ComfortLevel::MODERATE_DISCOMFORT;
    }

    // Slight deviation = slight discomfort
    return ComfortLevel::SLIGHT_DISCOMFORT;
}

const char* ComfortAnalyzer::generateRecommendation(TemperatureZone tempZone,
                                                    HumidityZone humidZone) const {
    // Temperature-based recommendations (priority)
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
            // Fall through to check humidity
            break;
    }

    // Humidity-based recommendations (if temperature is comfortable)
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
