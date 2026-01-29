/**
 * @file CloudConnector.cpp
 * @brief IOT101 Smart Classroom - Cloud Connectivity Implementation
 */

#include "CloudConnector.h"

// ============================================================================
// Constructor
// ============================================================================

CloudConnector::CloudConnector(const char* ssid, const char* password, const char* apiKey)
    : ssid_(ssid)
    , password_(password)
    , apiKey_(apiKey)
    , wifiStatus_(WiFiStatus::DISCONNECTED)
    , lastUploadTime_(0)
    , uploadCount_(0)
    , failureCount_(0)
    , connectionStartTime_(0) {}

// ============================================================================
// Initialization and Connection
// ============================================================================

bool CloudConnector::begin() {
#if !defined(NATIVE_BUILD) && !defined(WOKWI_SIMULATION)
    // Check for WiFi module
    if (WiFi.status() == WL_NO_MODULE) {
        Serial.println(F("ERROR: WiFi module not found. Check hardware connection."));
        return false;
    }

    // Check firmware version (optional warning)
    String fv = WiFi.firmwareVersion();
    if (fv < WIFI_FIRMWARE_LATEST_VERSION) {
        Serial.print(F("WARNING: WiFi firmware outdated ("));
        Serial.print(fv);
        Serial.println(F("). Consider updating for best performance."));
    }
#endif

    wifiStatus_ = WiFiStatus::DISCONNECTED;
    return true;
}

WiFiStatus CloudConnector::connect() {
#if !defined(NATIVE_BUILD) && !defined(WOKWI_SIMULATION)
    if (wifiStatus_ == WiFiStatus::CONNECTED) {
        return wifiStatus_;
    }

    wifiStatus_ = WiFiStatus::CONNECTING;
    connectionStartTime_ = millis();

    // Attempt connection
    int status = WiFi.begin(ssid_, password_);

    // Wait for connection with timeout
    unsigned long startTime = millis();
    while (WiFi.status() != WL_CONNECTED) {
        if (millis() - startTime > CONNECTION_TIMEOUT) {
            wifiStatus_ = WiFiStatus::CONNECTION_FAILED;
            return wifiStatus_;
        }
        delay(500);
    }

    wifiStatus_ = WiFiStatus::CONNECTED;
#else
    // Mock: always succeed in native build
    wifiStatus_ = WiFiStatus::CONNECTED;
#endif

    return wifiStatus_;
}

void CloudConnector::maintain() {
#if !defined(NATIVE_BUILD) && !defined(WOKWI_SIMULATION)
    if (WiFi.status() != WL_CONNECTED) {
        if (wifiStatus_ == WiFiStatus::CONNECTED) {
            // Lost connection
            Serial.println(F("WiFi: Connection lost"));
            wifiStatus_ = WiFiStatus::DISCONNECTED;
        }

        // Attempt reconnection (non-blocking check)
        static unsigned long lastReconnectAttempt = 0;
        if (millis() - lastReconnectAttempt > 10000) {
            Serial.println(F("WiFi: Attempting reconnection..."));
            lastReconnectAttempt = millis();
            WiFiStatus result = connect();
            if (result == WiFiStatus::CONNECTED) {
                Serial.println(F("WiFi: Reconnected successfully"));
            }
        }
    }
#endif
}

bool CloudConnector::isConnected() const {
#if !defined(NATIVE_BUILD) && !defined(WOKWI_SIMULATION)
    return WiFi.status() == WL_CONNECTED;
#else
    return wifiStatus_ == WiFiStatus::CONNECTED;
#endif
}

void CloudConnector::disconnect() {
#if !defined(NATIVE_BUILD) && !defined(WOKWI_SIMULATION)
    WiFi.disconnect();
#endif
    wifiStatus_ = WiFiStatus::DISCONNECTED;
}

// ============================================================================
// Data Upload
// ============================================================================

UploadResult CloudConnector::upload(const SensorData& data) {
    // Check WiFi connection
    if (!isConnected()) {
        failureCount_++;
        return UploadResult::WIFI_NOT_CONNECTED;
    }

    // Check rate limiting
    if (!canUpload()) {
        return UploadResult::RATE_LIMITED;
    }

#if !defined(NATIVE_BUILD) && !defined(WOKWI_SIMULATION)
    // Perform upload
    if (httpPost(data)) {
        uploadCount_++;
        lastUploadTime_ = millis();
        return UploadResult::SUCCESS;
    } else {
        failureCount_++;
        return UploadResult::HTTP_ERROR;
    }
#else
    // Mock: always succeed in native build
    uploadCount_++;
    lastUploadTime_ = millis();
    return UploadResult::SUCCESS;
#endif
}

bool CloudConnector::canUpload() const {
    if (lastUploadTime_ == 0) {
        return true;  // First upload
    }

    unsigned long elapsed = millis() - lastUploadTime_;
    return elapsed >= UPLOAD_INTERVAL;
}

unsigned long CloudConnector::getTimeUntilNextUpload() const {
    if (canUpload()) {
        return 0;
    }

    unsigned long elapsed = millis() - lastUploadTime_;
    return UPLOAD_INTERVAL - elapsed;
}

// ============================================================================
// Network Information
// ============================================================================

int CloudConnector::getSignalStrength() const {
#if !defined(NATIVE_BUILD) && !defined(WOKWI_SIMULATION)
    if (isConnected()) {
        return WiFi.RSSI();
    }
#endif
    return 0;
}

void CloudConnector::getIPAddress(char* buffer, size_t bufferSize) const {
    // Early return for invalid buffer
    if (buffer == nullptr || bufferSize == 0) {
        return;
    }

#if !defined(NATIVE_BUILD) && !defined(WOKWI_SIMULATION)
    if (isConnected()) {
        IPAddress ip = WiFi.localIP();
        snprintf(buffer, bufferSize, "%d.%d.%d.%d",
                 ip[0], ip[1], ip[2], ip[3]);
    } else {
        strncpy(buffer, "0.0.0.0", bufferSize - 1);
        buffer[bufferSize - 1] = '\0';
    }
#else
    strncpy(buffer, "127.0.0.1", bufferSize - 1);
    buffer[bufferSize - 1] = '\0';
#endif
}

// ============================================================================
// HTTP Implementation (Hardware Only)
// ============================================================================

#if !defined(NATIVE_BUILD) && !defined(WOKWI_SIMULATION)
bool CloudConnector::httpPost(const SensorData& data) {
    WiFiClient client;

    if (!client.connect(THINGSPEAK_HOST, HTTP_PORT)) {
        return false;
    }

    // Build POST data
    String postData = "api_key=";
    postData += apiKey_;
    postData += "&field1=";
    postData += String(data.temperature, 2);
    postData += "&field2=";
    postData += String(data.humidity, 2);
    postData += "&field3=";
    postData += String(data.comfortLevel);
    postData += "&field4=";
    postData += String(data.alertStatus);

    // Send HTTP POST request
    client.println("POST /update HTTP/1.1");
    client.println("Host: api.thingspeak.com");
    client.println("Connection: close");
    client.println("Content-Type: application/x-www-form-urlencoded");
    client.print("Content-Length: ");
    client.println(postData.length());
    client.println();
    client.print(postData);

    // Wait for response
    unsigned long timeout = millis() + 5000;
    while (!client.available() && millis() < timeout) {
        delay(10);
    }

    // Read response
    bool success = false;
    if (client.available()) {
        String response = client.readString();
        // ThingSpeak returns entry ID on success (non-zero number)
        // or 0 on failure
        int lastLine = response.lastIndexOf('\n');
        if (lastLine > 0) {
            String entryId = response.substring(lastLine + 1);
            entryId.trim();
            success = (entryId.toInt() > 0);
        }
    }

    client.stop();
    return success;
}
#endif

// ============================================================================
// Static Methods
// ============================================================================

const char* CloudConnector::getWiFiStatusName(WiFiStatus status) {
    switch (status) {
        case WiFiStatus::DISCONNECTED:
            return "Disconnected";
        case WiFiStatus::CONNECTING:
            return "Connecting";
        case WiFiStatus::CONNECTED:
            return "Connected";
        case WiFiStatus::CONNECTION_FAILED:
            return "Connection Failed";
        default:
            return "Unknown";
    }
}

const char* CloudConnector::getUploadResultName(UploadResult result) {
    switch (result) {
        case UploadResult::SUCCESS:
            return "Success";
        case UploadResult::WIFI_NOT_CONNECTED:
            return "WiFi Not Connected";
        case UploadResult::RATE_LIMITED:
            return "Rate Limited";
        case UploadResult::HTTP_ERROR:
            return "HTTP Error";
        case UploadResult::INVALID_API_KEY:
            return "Invalid API Key";
        default:
            return "Unknown";
    }
}
