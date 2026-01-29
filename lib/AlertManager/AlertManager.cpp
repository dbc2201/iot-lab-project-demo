/**
 * @file AlertManager.cpp
 * @brief IOT101 Smart Classroom - Alert System Implementation
 */

#include "AlertManager.h"

// ============================================================================
// Constructor and Initialization
// ============================================================================

AlertManager::AlertManager(uint8_t greenPin, uint8_t yellowPin,
                           uint8_t redPin, uint8_t buzzerPin)
    : greenPin_(greenPin)
    , yellowPin_(yellowPin)
    , redPin_(redPin)
    , buzzerPin_(buzzerPin)
    , currentLevel_(AlertLevel::NONE)
    , greenState_(LedState::OFF)
    , yellowState_(LedState::OFF)
    , redState_(LedState::OFF)
    , buzzerPattern_(BuzzerPattern::OFF)
    , lastBlinkTime_(0)
    , lastBuzzerTime_(0)
    , blinkState_(false)
    , buzzerStep_(0) {}

void AlertManager::begin() {
    // Configure pins as outputs
    pinMode(greenPin_, OUTPUT);
    pinMode(yellowPin_, OUTPUT);
    pinMode(redPin_, OUTPUT);
    pinMode(buzzerPin_, OUTPUT);

    // Start with all off
    allOff();
}

// ============================================================================
// Main Update Loop
// ============================================================================

void AlertManager::update() {
    updateLeds();
    updateBuzzer();
}

void AlertManager::updateLeds() {
    unsigned long currentTime = millis();

    // Update blink state
    bool slowBlink = calculateBlinkState(BLINK_SLOW_INTERVAL);
    bool fastBlink = calculateBlinkState(BLINK_FAST_INTERVAL);

    // Apply green LED state
    switch (greenState_) {
        case LedState::OFF:
            setLed(greenPin_, false);
            break;
        case LedState::ON:
            setLed(greenPin_, true);
            break;
        case LedState::BLINK_SLOW:
            setLed(greenPin_, slowBlink);
            break;
        case LedState::BLINK_FAST:
            setLed(greenPin_, fastBlink);
            break;
    }

    // Apply yellow LED state
    switch (yellowState_) {
        case LedState::OFF:
            setLed(yellowPin_, false);
            break;
        case LedState::ON:
            setLed(yellowPin_, true);
            break;
        case LedState::BLINK_SLOW:
            setLed(yellowPin_, slowBlink);
            break;
        case LedState::BLINK_FAST:
            setLed(yellowPin_, fastBlink);
            break;
    }

    // Apply red LED state
    switch (redState_) {
        case LedState::OFF:
            setLed(redPin_, false);
            break;
        case LedState::ON:
            setLed(redPin_, true);
            break;
        case LedState::BLINK_SLOW:
            setLed(redPin_, slowBlink);
            break;
        case LedState::BLINK_FAST:
            setLed(redPin_, fastBlink);
            break;
    }
}

void AlertManager::updateBuzzer() {
    unsigned long currentTime = millis();

    switch (buzzerPattern_) {
        case BuzzerPattern::OFF:
            noTone(buzzerPin_);
            buzzerStep_ = 0;
            break;

        case BuzzerPattern::BEEP_SINGLE:
            if (buzzerStep_ == 0) {
                tone(buzzerPin_, 1000, BEEP_DURATION);
                lastBuzzerTime_ = currentTime;
                buzzerStep_ = 1;
            } else if (buzzerStep_ == 1 && currentTime - lastBuzzerTime_ >= BEEP_DURATION) {
                noTone(buzzerPin_);
                buzzerPattern_ = BuzzerPattern::OFF;
                buzzerStep_ = 0;
            }
            break;

        case BuzzerPattern::BEEP_DOUBLE:
            if (buzzerStep_ == 0) {
                tone(buzzerPin_, 1000, BEEP_DURATION);
                lastBuzzerTime_ = currentTime;
                buzzerStep_ = 1;
            } else if (buzzerStep_ == 1 && currentTime - lastBuzzerTime_ >= BEEP_DURATION + BEEP_PAUSE) {
                tone(buzzerPin_, 1000, BEEP_DURATION);
                lastBuzzerTime_ = currentTime;
                buzzerStep_ = 2;
            } else if (buzzerStep_ == 2 && currentTime - lastBuzzerTime_ >= BEEP_DURATION) {
                noTone(buzzerPin_);
                buzzerPattern_ = BuzzerPattern::OFF;
                buzzerStep_ = 0;
            }
            break;

        case BuzzerPattern::BEEP_TRIPLE:
            if (buzzerStep_ == 0) {
                tone(buzzerPin_, 1000, BEEP_DURATION);
                lastBuzzerTime_ = currentTime;
                buzzerStep_ = 1;
            } else if (buzzerStep_ == 1 && currentTime - lastBuzzerTime_ >= BEEP_DURATION + BEEP_PAUSE) {
                tone(buzzerPin_, 1000, BEEP_DURATION);
                lastBuzzerTime_ = currentTime;
                buzzerStep_ = 2;
            } else if (buzzerStep_ == 2 && currentTime - lastBuzzerTime_ >= BEEP_DURATION + BEEP_PAUSE) {
                tone(buzzerPin_, 1000, BEEP_DURATION);
                lastBuzzerTime_ = currentTime;
                buzzerStep_ = 3;
            } else if (buzzerStep_ == 3 && currentTime - lastBuzzerTime_ >= BEEP_DURATION) {
                noTone(buzzerPin_);
                buzzerPattern_ = BuzzerPattern::OFF;
                buzzerStep_ = 0;
            }
            break;

        case BuzzerPattern::ALARM:
            // Continuous alarm pattern
            if (buzzerStep_ == 0) {
                tone(buzzerPin_, 1500, ALARM_ON_DURATION);
                lastBuzzerTime_ = currentTime;
                buzzerStep_ = 1;
            } else if (buzzerStep_ == 1 && currentTime - lastBuzzerTime_ >= ALARM_ON_DURATION) {
                noTone(buzzerPin_);
                lastBuzzerTime_ = currentTime;
                buzzerStep_ = 2;
            } else if (buzzerStep_ == 2 && currentTime - lastBuzzerTime_ >= ALARM_OFF_DURATION) {
                tone(buzzerPin_, 2000, ALARM_ON_DURATION);
                lastBuzzerTime_ = currentTime;
                buzzerStep_ = 3;
            } else if (buzzerStep_ == 3 && currentTime - lastBuzzerTime_ >= ALARM_ON_DURATION) {
                noTone(buzzerPin_);
                lastBuzzerTime_ = currentTime;
                buzzerStep_ = 0;  // Loop back
            }
            break;
    }
}

// ============================================================================
// Alert Level Management
// ============================================================================

void AlertManager::setAlertLevel(AlertLevel level) {
    if (level != currentLevel_) {
        currentLevel_ = level;
        applyAlertLevel();
    }
}

void AlertManager::applyAlertLevel() {
    // Reset all states first
    greenState_ = LedState::OFF;
    yellowState_ = LedState::OFF;
    redState_ = LedState::OFF;
    buzzerPattern_ = BuzzerPattern::OFF;

    switch (currentLevel_) {
        case AlertLevel::NONE:
            // All off - default state
            break;

        case AlertLevel::INFO:
            greenState_ = LedState::ON;
            break;

        case AlertLevel::WARNING:
            yellowState_ = LedState::BLINK_SLOW;
            buzzerPattern_ = BuzzerPattern::BEEP_DOUBLE;
            break;

        case AlertLevel::CRITICAL:
            redState_ = LedState::BLINK_FAST;
            buzzerPattern_ = BuzzerPattern::ALARM;
            break;
    }
}

// ============================================================================
// Manual Control Methods
// ============================================================================

void AlertManager::setLedState(uint8_t pin, LedState state) {
    if (pin == greenPin_) {
        greenState_ = state;
    } else if (pin == yellowPin_) {
        yellowState_ = state;
    } else if (pin == redPin_) {
        redState_ = state;
    }
}

void AlertManager::setBuzzerPattern(BuzzerPattern pattern) {
    if (pattern != buzzerPattern_) {
        buzzerPattern_ = pattern;
        buzzerStep_ = 0;
        lastBuzzerTime_ = millis();
    }
}

void AlertManager::allOff() {
    currentLevel_ = AlertLevel::NONE;
    greenState_ = LedState::OFF;
    yellowState_ = LedState::OFF;
    redState_ = LedState::OFF;
    buzzerPattern_ = BuzzerPattern::OFF;

    setLed(greenPin_, false);
    setLed(yellowPin_, false);
    setLed(redPin_, false);
    noTone(buzzerPin_);
}

// ============================================================================
// Self-Test (Blocking)
// ============================================================================

#ifndef NATIVE_BUILD
void AlertManager::selfTest() {
    allOff();

    // Test each LED
    digitalWrite(greenPin_, HIGH);
    delay(300);
    digitalWrite(greenPin_, LOW);

    digitalWrite(yellowPin_, HIGH);
    delay(300);
    digitalWrite(yellowPin_, LOW);

    digitalWrite(redPin_, HIGH);
    delay(300);
    digitalWrite(redPin_, LOW);

    // Test buzzer
    tone(buzzerPin_, 1000, 200);
    delay(300);
    tone(buzzerPin_, 1500, 200);
    delay(300);
    tone(buzzerPin_, 2000, 200);
    delay(300);

    allOff();
}
#else
void AlertManager::selfTest() {
    // No-op in native build
}
#endif

// ============================================================================
// Static Methods
// ============================================================================

const char* AlertManager::getAlertLevelName(AlertLevel level) {
    switch (level) {
        case AlertLevel::NONE:
            return "None";
        case AlertLevel::INFO:
            return "Info";
        case AlertLevel::WARNING:
            return "Warning";
        case AlertLevel::CRITICAL:
            return "Critical";
        default:
            return "Unknown";
    }
}

// ============================================================================
// Private Helper Methods
// ============================================================================

void AlertManager::setLed(uint8_t pin, bool on) {
    digitalWrite(pin, on ? HIGH : LOW);
}

bool AlertManager::calculateBlinkState(unsigned long interval) {
    unsigned long currentTime = millis();
    return ((currentTime / interval) % 2) == 0;
}
