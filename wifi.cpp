#include "wifi.h"
#include <ESP8266WiFi.h>

// =====================================================
// INTERNAL CONFIGURATION
// =====================================================

#define WIFI_CONNECT_TIMEOUT 20000

// =====================================================
// INTERNAL VARIABLES
// =====================================================

static WifiNetwork networks[WIFI_MAX_NETWORKS];

static uint8_t networkCount = 0;

static bool scanRunning = false;

static WifiState wifiState = WIFI_STATE_IDLE;

static unsigned long connectionStartedAt = 0;

static char currentSSID[WIFI_SSID_LENGTH] = {0};

// =====================================================
// INTERNAL FUNCTIONS
// =====================================================

static void wifiClearNetworks() {

    networkCount = 0;

    memset(networks, 0, sizeof(networks));
}

// -----------------------------------------------------

static void wifiStoreNetworks(int count) {

    wifiClearNetworks();

    if (count <= 0) {
        Serial.println("[WIFI] No networks found");
        return;
    }

    uint8_t total = min((int)WIFI_MAX_NETWORKS, count);

    for (uint8_t i = 0; i < total; i++) {

        String ssid = WiFi.SSID(i);

        strncpy(
            networks[i].ssid,
            ssid.c_str(),
            WIFI_SSID_LENGTH - 1
        );

        networks[i].ssid[WIFI_SSID_LENGTH - 1] = '\0';

        networks[i].rssi = WiFi.RSSI(i);

        networks[i].encryptionType =
            (uint8_t)WiFi.encryptionType(i);

        networks[i].channel = WiFi.channel(i);

        networks[i].secure =
            networks[i].encryptionType != ENC_TYPE_NONE;

        networkCount++;

        Serial.printf(
            "[WIFI] %02u | SSID: %s | RSSI: %d dBm | CH: %u | %s\n",
            i,
            networks[i].ssid,
            networks[i].rssi,
            networks[i].channel,
            networks[i].secure ? "SECURED" : "OPEN"
        );
    }

    Serial.printf(
        "[WIFI] Scan complete: %u networks\n",
        networkCount
    );
}

// =====================================================
// INITIALIZATION
// =====================================================

void wifiInit() {

    Serial.println("[WIFI] Initialization START");

    WiFi.persistent(false);

    WiFi.mode(WIFI_STA);

    WiFi.setAutoReconnect(true);

    wifiState = WIFI_STATE_DISCONNECTED;

    wifiClearNetworks();

    scanRunning = false;

    Serial.println("[WIFI] Mode: STATION");
    Serial.println("[WIFI] Auto reconnect: ENABLED");
    Serial.println("[WIFI] Initialization COMPLETE");
}

// =====================================================
// NETWORK SCANNING
// =====================================================

bool wifiScanStart() {

    if (scanRunning) {

        Serial.println("[WIFI] Scan already running");

        return false;
    }

    Serial.println("[WIFI] Starting network scan");

    wifiClearNetworks();

    WiFi.scanDelete();

    int result = WiFi.scanNetworks(true, true);

    if (result == WIFI_SCAN_FAILED) {

        Serial.println("[WIFI] Scan start FAILED");

        return false;
    }

    if (result >= 0) {

        wifiStoreNetworks(result);

        return true;
    }

    scanRunning = true;

    Serial.println("[WIFI] Scan running asynchronously");

    return true;
}

// -----------------------------------------------------

void wifiScanUpdate() {

    if (!scanRunning) {
        return;
    }

    int result = WiFi.scanComplete();

    if (result == WIFI_SCAN_RUNNING) {
        return;
    }

    scanRunning = false;

    if (result == WIFI_SCAN_FAILED) {

        Serial.println("[WIFI] Scan FAILED");

        WiFi.scanDelete();

        return;
    }

    wifiStoreNetworks(result);

    WiFi.scanDelete();
}

// -----------------------------------------------------

bool wifiIsScanning() {

    return scanRunning;
}

// -----------------------------------------------------

uint8_t wifiGetNetworkCount() {

    return networkCount;
}

// -----------------------------------------------------

const WifiNetwork* wifiGetNetwork(uint8_t index) {

    if (index >= networkCount) {
        return nullptr;
    }

    return &networks[index];
}

// =====================================================
// CONNECTION
// =====================================================

bool wifiConnect(
    const char* ssid,
    const char* password
) {

    if (ssid == nullptr || ssid[0] == '\0') {

        Serial.println("[WIFI] Invalid SSID");

        return false;
    }

    if (scanRunning) {

        Serial.println("[WIFI] Cancelling active scan");

        WiFi.scanDelete();

        scanRunning = false;
    }

    strncpy(
        currentSSID,
        ssid,
        WIFI_SSID_LENGTH - 1
    );

    currentSSID[WIFI_SSID_LENGTH - 1] = '\0';

    Serial.printf(
        "[WIFI] Connecting to: %s\n",
        currentSSID
    );

    WiFi.disconnect();

    WiFi.begin(
        ssid,
        password != nullptr ? password : ""
    );

    connectionStartedAt = millis();

    wifiState = WIFI_STATE_CONNECTING;

    return true;
}

// -----------------------------------------------------

void wifiDisconnect() {

    Serial.println("[WIFI] Disconnecting");

    WiFi.disconnect();

    wifiState = WIFI_STATE_DISCONNECTED;

    currentSSID[0] = '\0';
}

// =====================================================
// CONNECTION UPDATE
// =====================================================

void wifiUpdate() {

    wifiScanUpdate();

    wl_status_t status = WiFi.status();

    if (status == WL_CONNECTED) {

        if (wifiState != WIFI_STATE_CONNECTED) {

            wifiState = WIFI_STATE_CONNECTED;

            strncpy(
                currentSSID,
                WiFi.SSID().c_str(),
                WIFI_SSID_LENGTH - 1
            );

            currentSSID[WIFI_SSID_LENGTH - 1] = '\0';

            Serial.println("[WIFI] CONNECTED");

            Serial.printf(
                "[WIFI] SSID: %s\n",
                currentSSID
            );

            Serial.print("[WIFI] IP: ");
            Serial.println(WiFi.localIP());

            Serial.printf(
                "[WIFI] RSSI: %d dBm\n",
                WiFi.RSSI()
            );
        }

        return;
    }

    if (wifiState == WIFI_STATE_CONNECTING) {

        if (
            millis() - connectionStartedAt >=
            WIFI_CONNECT_TIMEOUT
        ) {

            Serial.println("[WIFI] Connection TIMEOUT");

            WiFi.disconnect();

            wifiState = WIFI_STATE_ERROR;
        }

        return;
    }

    if (wifiState == WIFI_STATE_CONNECTED) {

        Serial.println("[WIFI] Connection LOST");

        wifiState = WIFI_STATE_DISCONNECTED;
    }
}

// =====================================================
// STATUS
// =====================================================

WifiState wifiGetState() {

    return wifiState;
}

// -----------------------------------------------------

bool wifiIsConnected() {

    return WiFi.status() == WL_CONNECTED;
}

// -----------------------------------------------------

const char* wifiGetSSID() {

    return currentSSID;
}

// -----------------------------------------------------

String wifiGetIP() {

    if (!wifiIsConnected()) {
        return "0.0.0.0";
    }

    return WiFi.localIP().toString();
}

// -----------------------------------------------------

int32_t wifiGetRSSI() {

    if (!wifiIsConnected()) {
        return 0;
    }

    return WiFi.RSSI();
}

