/**
 * @file CloudConnector.h
 * @brief IOT101 Smart Classroom - Cloud Connectivity Library
 *
 * Manages WiFi connectivity and ThingSpeak data uploads for the
 * Arduino Uno R4 WiFi. Provides non-blocking connection management
 * and rate-limited uploads.
 *
 * @author IOT101 Course Staff
 * @version 1.0.0
 */

#ifndef CLOUD_CONNECTOR_H
#define CLOUD_CONNECTOR_H

#if !defined(NATIVE_BUILD) && !defined(WOKWI_SIMULATION)
    #include <Arduino.h>
    #include <WiFiS3.h>
#else
    // Mock/stub mode for native testing and Wokwi simulation (no WiFi support)
    #ifndef WOKWI_SIMULATION
        #include <cstdint>
        #include <cstring>
    #else
        #include <Arduino.h>  // Still need Arduino for Wokwi
    #endif
    // Mock definitions for native testing and simulation
    #define WL_CONNECTED 3
    #define WL_IDLE_STATUS 0
    #ifndef NATIVE_BUILD
        // millis() is available in Arduino but we don't have WiFi
    #else
        inline unsigned long millis() { return 0; }
    #endif
#endif

// ============================================================================
// Enums and Type Definitions
// ============================================================================

/**
 * @brief WiFi connection status
 */
enum class WiFiStatus : uint8_t {
    DISCONNECTED,     ///< Not connected to WiFi
    CONNECTING,       ///< Connection in progress
    CONNECTED,        ///< Successfully connected
    CONNECTION_FAILED ///< Connection attempt failed
};

/**
 * @brief Result of cloud upload operation
 */
enum class UploadResult : uint8_t {
    SUCCESS,           ///< Data uploaded successfully
    WIFI_NOT_CONNECTED, ///< No WiFi connection
    RATE_LIMITED,      ///< Upload too soon (ThingSpeak minimum 15s)
    HTTP_ERROR,        ///< HTTP request failed
    INVALID_API_KEY    ///< API key rejected
};

/**
 * @brief Sensor data package for upload
 */
struct SensorData {
    float temperature;    ///< Temperature in Celsius
    float humidity;       ///< Relative humidity percentage
    uint8_t comfortLevel; ///< Comfort level (0-3)
    uint8_t alertStatus;  ///< Alert status (0-3)

    SensorData()
        : temperature(0.0f)
        , humidity(0.0f)
        , comfortLevel(0)
        , alertStatus(0) {}

    SensorData(float temp, float humid, uint8_t comfort, uint8_t alert)
        : temperature(temp)
        , humidity(humid)
        , comfortLevel(comfort)
        , alertStatus(alert) {}
};

// ============================================================================
// CloudConnector Class
// ============================================================================

/**
 * @class CloudConnector
 * @brief Manages WiFi and ThingSpeak cloud connectivity
 *
 * This class handles WiFi connection management and data uploads
 * to ThingSpeak. It enforces rate limiting and provides status
 * feedback for monitoring.
 *
 * @par Example Usage:
 * @code
 * CloudConnector cloud("MyWiFi", "password", "API_KEY");
 * cloud.begin();
 *
 * // In loop:
 * cloud.maintain();  // Maintains WiFi connection
 *
 * if (cloud.isConnected()) {
 *     SensorData data = {23.5, 45.0, 0, 0};
 *     UploadResult result = cloud.upload(data);
 * }
 * @endcode
 */
class CloudConnector {
public:
    /**
     * @brief Construct CloudConnector with credentials
     * @param ssid WiFi network name
     * @param password WiFi password
     * @param apiKey ThingSpeak Write API Key
     */
    CloudConnector(const char* ssid, const char* password, const char* apiKey);

    /**
     * @brief Initialize WiFi module
     * @return true if initialization successful
     */
    bool begin();

    /**
     * @brief Attempt to connect to WiFi
     * @return Current WiFi status
     */
    WiFiStatus connect();

    /**
     * @brief Maintain WiFi connection (call regularly)
     *
     * Checks connection status and reconnects if needed.
     */
    void maintain();

    /**
     * @brief Check if connected to WiFi
     * @return true if connected
     */
    bool isConnected() const;

    /**
     * @brief Upload sensor data to ThingSpeak
     * @param data Sensor data to upload
     * @return Result of upload operation
     */
    UploadResult upload(const SensorData& data);

    /**
     * @brief Check if enough time has passed since last upload
     * @return true if upload is allowed
     */
    bool canUpload() const;

    /**
     * @brief Get time until next upload is allowed
     * @return Milliseconds until upload allowed (0 if ready)
     */
    unsigned long getTimeUntilNextUpload() const;

    /**
     * @brief Get current WiFi status
     * @return Current WiFiStatus
     */
    WiFiStatus getWiFiStatus() const { return wifiStatus_; }

    /**
     * @brief Get number of successful uploads
     * @return Upload count
     */
    unsigned long getUploadCount() const { return uploadCount_; }

    /**
     * @brief Get number of failed uploads
     * @return Failure count
     */
    unsigned long getFailureCount() const { return failureCount_; }

    /**
     * @brief Get WiFi signal strength
     * @return RSSI value (negative dBm)
     */
    int getSignalStrength() const;

    /**
     * @brief Get IP address as string
     * @param buffer Buffer to store IP string
     * @param bufferSize Size of buffer
     */
    void getIPAddress(char* buffer, size_t bufferSize) const;

    /**
     * @brief Disconnect from WiFi
     */
    void disconnect();

    /**
     * @brief Get human-readable WiFi status name
     * @param status WiFi status
     * @return String name
     */
    static const char* getWiFiStatusName(WiFiStatus status);

    /**
     * @brief Get human-readable upload result name
     * @param result Upload result
     * @return String name
     */
    static const char* getUploadResultName(UploadResult result);

private:
    // Credentials
    const char* ssid_;
    const char* password_;
    const char* apiKey_;

    // State
    WiFiStatus wifiStatus_;
    unsigned long lastUploadTime_;
    unsigned long uploadCount_;
    unsigned long failureCount_;
    unsigned long connectionStartTime_;

    // Configuration
    static constexpr unsigned long UPLOAD_INTERVAL = 15000;  // ThingSpeak minimum
    static constexpr unsigned long CONNECTION_TIMEOUT = 30000;
    static constexpr int HTTP_PORT = 80;
    static constexpr const char* THINGSPEAK_HOST = "api.thingspeak.com";

#ifndef NATIVE_BUILD
    /**
     * @brief Perform HTTP POST to ThingSpeak
     * @param data Sensor data to upload
     * @return true if successful
     */
    bool httpPost(const SensorData& data);
#endif
};

#endif  // CLOUD_CONNECTOR_H
