/**
 * @file ComfortAnalyzer.h
 * @brief IOT101 Smart Classroom - Thermal Comfort Analysis Library
 *
 * Analyzes temperature and humidity readings to determine thermal comfort levels
 * based on simplified ASHRAE Standard 55 comfort zones.
 *
 * Comfort zones are defined as:
 * - Temperature: 20-26°C (68-79°F)
 * - Humidity: 30-60%
 *
 * @author IOT101 Course Staff
 * @version 1.0.0
 */

#ifndef COMFORT_ANALYZER_H
#define COMFORT_ANALYZER_H

#ifndef NATIVE_BUILD
    #include <Arduino.h>
#else
    #include <cstdint>
#endif

// ============================================================================
// Enums and Type Definitions
// ============================================================================

/**
 * @brief Overall comfort level classification
 */
enum class ComfortLevel : uint8_t {
    COMFORTABLE,     ///< Both temperature and humidity in comfort zone
    SLIGHT_DISCOMFORT, ///< One parameter slightly outside comfort zone
    MODERATE_DISCOMFORT, ///< One parameter moderately outside comfort zone
    SEVERE_DISCOMFORT  ///< Critical conditions - action required
};

/**
 * @brief Temperature zone classification
 */
enum class TemperatureZone : uint8_t {
    CRITICAL_COLD,   ///< Below 15°C - Health risk
    TOO_COLD,        ///< 15-18°C - Uncomfortable cold
    SLIGHTLY_COOL,   ///< 18-20°C - Slightly below comfort
    COMFORTABLE,     ///< 20-26°C - Ideal range
    SLIGHTLY_WARM,   ///< 26-28°C - Slightly above comfort
    TOO_HOT,         ///< 28-32°C - Uncomfortable hot
    CRITICAL_HOT     ///< Above 32°C - Health risk
};

/**
 * @brief Humidity zone classification
 */
enum class HumidityZone : uint8_t {
    VERY_DRY,        ///< Below 25% - May cause irritation
    DRY,             ///< 25-30% - Below comfort
    COMFORTABLE,     ///< 30-60% - Ideal range
    HUMID,           ///< 60-70% - Above comfort
    VERY_HUMID       ///< Above 70% - May cause mold issues
};

/**
 * @brief Complete comfort analysis result
 */
struct ComfortAnalysis {
    ComfortLevel overallComfort;      ///< Overall comfort assessment
    TemperatureZone tempZone;         ///< Temperature classification
    HumidityZone humidityZone;        ///< Humidity classification
    float temperature;                 ///< Input temperature value
    float humidity;                    ///< Input humidity value
    const char* recommendation;        ///< Suggested action
    bool requiresAlert;                ///< Should trigger alert system

    ComfortAnalysis()
        : overallComfort(ComfortLevel::COMFORTABLE)
        , tempZone(TemperatureZone::COMFORTABLE)
        , humidityZone(HumidityZone::COMFORTABLE)
        , temperature(0.0f)
        , humidity(0.0f)
        , recommendation("Conditions are comfortable")
        , requiresAlert(false) {}
};

// ============================================================================
// ComfortAnalyzer Class
// ============================================================================

/**
 * @class ComfortAnalyzer
 * @brief Analyzes environmental conditions for human comfort
 *
 * Based on simplified ASHRAE Standard 55 guidelines, this class
 * evaluates temperature and humidity readings to provide comfort
 * assessments and recommendations.
 *
 * @par Example Usage:
 * @code
 * ComfortAnalyzer analyzer;
 *
 * ComfortAnalysis result = analyzer.analyze(23.5, 45.0);
 *
 * Serial.println(analyzer.getComfortLevelName(result.overallComfort));
 * Serial.println(result.recommendation);
 * @endcode
 */
class ComfortAnalyzer {
public:
    /**
     * @brief Default constructor with standard comfort thresholds
     */
    ComfortAnalyzer();

    /**
     * @brief Constructor with custom comfort thresholds
     * @param tempMin Minimum comfortable temperature (default: 20°C)
     * @param tempMax Maximum comfortable temperature (default: 26°C)
     * @param humidMin Minimum comfortable humidity (default: 30%)
     * @param humidMax Maximum comfortable humidity (default: 60%)
     */
    ComfortAnalyzer(float tempMin, float tempMax, float humidMin, float humidMax);

    /**
     * @brief Analyze temperature and humidity for comfort
     * @param temperature Temperature in Celsius
     * @param humidity Relative humidity percentage
     * @return ComfortAnalysis with complete assessment
     */
    ComfortAnalysis analyze(float temperature, float humidity);

    /**
     * @brief Classify temperature into zones
     * @param temperature Temperature in Celsius
     * @return TemperatureZone classification
     */
    TemperatureZone classifyTemperature(float temperature) const;

    /**
     * @brief Classify humidity into zones
     * @param humidity Relative humidity percentage
     * @return HumidityZone classification
     */
    HumidityZone classifyHumidity(float humidity) const;

    /**
     * @brief Get human-readable name for comfort level
     * @param level The comfort level
     * @return String name of the level
     */
    static const char* getComfortLevelName(ComfortLevel level);

    /**
     * @brief Get human-readable name for temperature zone
     * @param zone The temperature zone
     * @return String name of the zone
     */
    static const char* getTemperatureZoneName(TemperatureZone zone);

    /**
     * @brief Get human-readable name for humidity zone
     * @param zone The humidity zone
     * @return String name of the zone
     */
    static const char* getHumidityZoneName(HumidityZone zone);

    /**
     * @brief Check if conditions require an alert
     * @param analysis The comfort analysis result
     * @return true if alert should be triggered
     */
    static bool shouldAlert(const ComfortAnalysis& analysis);

    // Getters for threshold values
    float getTempComfortMin() const { return tempComfortMin_; }
    float getTempComfortMax() const { return tempComfortMax_; }
    float getHumidComfortMin() const { return humidComfortMin_; }
    float getHumidComfortMax() const { return humidComfortMax_; }

private:
    // Comfort zone boundaries (configurable)
    float tempComfortMin_;
    float tempComfortMax_;
    float humidComfortMin_;
    float humidComfortMax_;

    // Fixed threshold boundaries (prefixed to avoid collision with config.h macros)
    static constexpr float kTempCriticalLow = 15.0f;
    static constexpr float kTempWarningLow = 18.0f;
    static constexpr float kTempWarningHigh = 28.0f;
    static constexpr float kTempCriticalHigh = 32.0f;

    static constexpr float kHumidVeryDry = 25.0f;
    static constexpr float kHumidVeryHumid = 70.0f;

    /**
     * @brief Determine overall comfort level from zones
     * @param tempZone Temperature classification
     * @param humidZone Humidity classification
     * @return Overall comfort level
     */
    ComfortLevel determineOverallComfort(TemperatureZone tempZone,
                                         HumidityZone humidZone) const;

    /**
     * @brief Generate recommendation based on analysis
     * @param tempZone Temperature classification
     * @param humidZone Humidity classification
     * @return Recommendation string
     */
    const char* generateRecommendation(TemperatureZone tempZone,
                                       HumidityZone humidZone) const;
};

#endif  // COMFORT_ANALYZER_H
