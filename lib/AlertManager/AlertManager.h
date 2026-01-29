/**
 * @file AlertManager.h
 * @brief IOT101 Smart Classroom - Alert System Library
 *
 * Manages visual (LED) and audio (buzzer) alerts for the Smart Classroom
 * system. Uses non-blocking timing to allow concurrent operations.
 *
 * Features:
 * - Multi-LED status indication (green, yellow, red)
 * - Configurable buzzer patterns
 * - Non-blocking operation using millis()
 *
 * @author IOT101 Course Staff
 * @version 1.0.0
 */

#ifndef ALERT_MANAGER_H
#define ALERT_MANAGER_H

#ifndef NATIVE_BUILD
    #include <Arduino.h>
#else
    #include <cstdint>
    // Mock Arduino functions for native testing
    #define HIGH 1
    #define LOW 0
    #define OUTPUT 1
    #define INPUT 0
    inline void pinMode(int, int) {}
    inline void digitalWrite(int, int) {}
    inline void tone(int, int, int) {}
    inline void noTone(int) {}
    inline unsigned long millis() { return 0; }
#endif

// ============================================================================
// Enums and Type Definitions
// ============================================================================

/**
 * @brief Alert severity levels
 */
enum class AlertLevel : uint8_t {
    NONE,      ///< No alert - all clear
    INFO,      ///< Informational - green LED
    WARNING,   ///< Warning - yellow LED
    CRITICAL   ///< Critical - red LED + buzzer
};

/**
 * @brief LED states for visual indication
 */
enum class LedState : uint8_t {
    OFF,           ///< LED off
    ON,            ///< LED on solid
    BLINK_SLOW,    ///< Slow blink (1 Hz)
    BLINK_FAST     ///< Fast blink (4 Hz)
};

/**
 * @brief Buzzer patterns for audio alerts
 */
enum class BuzzerPattern : uint8_t {
    OFF,           ///< No sound
    BEEP_SINGLE,   ///< Single beep
    BEEP_DOUBLE,   ///< Two quick beeps
    BEEP_TRIPLE,   ///< Three quick beeps
    ALARM          ///< Continuous alarm pattern
};

// ============================================================================
// AlertManager Class
// ============================================================================

/**
 * @class AlertManager
 * @brief Manages LED and buzzer alerts with non-blocking operation
 *
 * This class provides a state-machine-based alert system that doesn't
 * block the main loop. It manages three LEDs and an active buzzer.
 *
 * @par Example Usage:
 * @code
 * AlertManager alerts(8, 9, 10, 11);  // green, yellow, red, buzzer pins
 * alerts.begin();
 *
 * // In loop:
 * alerts.setAlertLevel(AlertLevel::WARNING);
 * alerts.update();  // Must be called regularly
 * @endcode
 */
class AlertManager {
public:
    /**
     * @brief Construct AlertManager with pin assignments
     * @param greenPin Pin for green LED
     * @param yellowPin Pin for yellow LED
     * @param redPin Pin for red LED
     * @param buzzerPin Pin for active buzzer
     */
    AlertManager(uint8_t greenPin, uint8_t yellowPin,
                 uint8_t redPin, uint8_t buzzerPin);

    /**
     * @brief Initialize pins and set initial state
     */
    void begin();

    /**
     * @brief Update alert states (call every loop iteration)
     *
     * This method must be called regularly to update LED blinking
     * and buzzer patterns. It uses non-blocking timing.
     */
    void update();

    /**
     * @brief Set the current alert level
     * @param level The alert severity level
     */
    void setAlertLevel(AlertLevel level);

    /**
     * @brief Get the current alert level
     * @return Current AlertLevel
     */
    AlertLevel getAlertLevel() const { return currentLevel_; }

    /**
     * @brief Manually set LED state
     * @param pin LED pin number
     * @param state Desired LED state
     */
    void setLedState(uint8_t pin, LedState state);

    /**
     * @brief Set buzzer pattern
     * @param pattern Desired buzzer pattern
     */
    void setBuzzerPattern(BuzzerPattern pattern);

    /**
     * @brief Turn all LEDs and buzzer off
     */
    void allOff();

    /**
     * @brief Check if any alert is active
     * @return true if alert level is not NONE
     */
    bool isAlerting() const { return currentLevel_ != AlertLevel::NONE; }

    /**
     * @brief Perform a test sequence of all indicators
     * @note This is blocking - only use for testing
     */
    void selfTest();

    /**
     * @brief Get human-readable alert level name
     * @param level The alert level
     * @return String name
     */
    static const char* getAlertLevelName(AlertLevel level);

private:
    // Pin assignments
    uint8_t greenPin_;
    uint8_t yellowPin_;
    uint8_t redPin_;
    uint8_t buzzerPin_;

    // Current states
    AlertLevel currentLevel_;
    LedState greenState_;
    LedState yellowState_;
    LedState redState_;
    BuzzerPattern buzzerPattern_;

    // Timing for non-blocking operation
    unsigned long lastBlinkTime_;
    unsigned long lastBuzzerTime_;
    bool blinkState_;
    uint8_t buzzerStep_;

    // Timing constants
    static constexpr unsigned long BLINK_SLOW_INTERVAL = 1000;  // 1 Hz
    static constexpr unsigned long BLINK_FAST_INTERVAL = 250;   // 4 Hz
    static constexpr unsigned long BEEP_DURATION = 100;
    static constexpr unsigned long BEEP_PAUSE = 100;
    static constexpr unsigned long ALARM_ON_DURATION = 200;
    static constexpr unsigned long ALARM_OFF_DURATION = 100;

    /**
     * @brief Update LED blinking states
     */
    void updateLeds();

    /**
     * @brief Update buzzer pattern
     */
    void updateBuzzer();

    /**
     * @brief Apply LED state based on current level
     */
    void applyAlertLevel();

    /**
     * @brief Set physical LED output
     * @param pin LED pin
     * @param on true for HIGH, false for LOW
     */
    void setLed(uint8_t pin, bool on);

    /**
     * @brief Calculate current blink state for given interval
     * @param interval Blink interval in milliseconds
     * @return true if LED should be on
     */
    bool calculateBlinkState(unsigned long interval);
};

#endif  // ALERT_MANAGER_H
