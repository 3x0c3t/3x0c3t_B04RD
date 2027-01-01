#ifndef WIFI_H
#define WIFI_H

#include <Arduino.h>

// =====================================================
// WIFI CONFIGURATION
// =====================================================

#define WIFI_MAX_NETWORKS 20
#define WIFI_SSID_LENGTH  33

// =====================================================
// WIFI STATES
// =====================================================

enum WifiState {
    WIFI_STATE_IDLE,
    WIFI_STATE_CONNECTING,
    WIFI_STATE_CONNECTED,
    WIFI_STATE_DISCONNECTED,
    WIFI_STATE_ERROR
};

// =====================================================
// NETWORK INFORMATION
// =====================================================

struct WifiNetwork {
    char ssid[WIFI_SSID_LENGTH];
    int32_t rssi;
    uint8_t encryptionType;
    uint8_t channel;
    bool secure;
};

// =====================================================
// INITIALIZATION
// =====================================================

void wifiInit();

// =====================================================
// NETWORK SCANNING
// =====================================================

bool wifiScanStart();
void wifiScanUpdate();
bool wifiIsScanning();

uint8_t wifiGetNetworkCount();

const WifiNetwork* wifiGetNetwork(uint8_t index);

// =====================================================
// CONNECTION
// =====================================================

bool wifiConnect(const char* ssid, const char* password);

void wifiDisconnect();

void wifiUpdate();

// =====================================================
// STATUS
// =====================================================

WifiState wifiGetState();

bool wifiIsConnected();

const char* wifiGetSSID();

String wifiGetIP();

int32_t wifiGetRSSI();

#endif
