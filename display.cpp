#include "config.h"
#include "display.h"
#include "wifi.h"
#include <ESP8266WiFi.h>
#include <string.h>


// =====================================================
// TFT INSTANCE
// =====================================================

Adafruit_ILI9341 tft(TFT_CS, TFT_DC, TFT_RST);


// =====================================================
// INITIALISATION
// =====================================================

void displayInit() {

    pinMode(TFT_CS, OUTPUT);
    pinMode(TOUCH_CS, OUTPUT);

    digitalWrite(TFT_CS, HIGH);
    digitalWrite(TOUCH_CS, HIGH);

    SPI.begin();

    tft.begin();
    tft.setRotation(TFT_ROTATION);

    tft.fillScreen(COLOR_BACKGROUND);

    Serial.println("[DISPLAY] ILI9341 initialized");
}


// =====================================================
// SPLASHSCREEN
// =====================================================

void displaySplash() {

    Serial.println("[DISPLAY] SplashScreen START");

    tft.fillScreen(COLOR_BACKGROUND);

    tft.setTextColor(COLOR_FOREGROUND);
    tft.setTextSize(2);
    tft.setCursor(35, 125);
    tft.println("3x0c3t");

    tft.setTextColor(COLOR_ACCENT);
    tft.setTextSize(2);
    tft.setCursor(35, 155);
    tft.println("B04RD");

    tft.drawFastHLine(20, 190, 200, COLOR_ACCENT);

    tft.setTextSize(1);
    tft.setTextColor(COLOR_FOREGROUND);
    tft.setCursor(65, 205);
    tft.println("M4K3 W1TH L0VE");

    Serial.println("[DISPLAY] SplashScreen COMPLETE");

    delay(SPLASH_DURATION);
}


// =====================================================
// HEADER
// =====================================================

void displayHeader() {

    Serial.println("[HEADER] START");

    int16_t textX;
    int16_t textY;
    uint16_t textW;
    uint16_t textH;

    tft.fillRect(0, 0, SCREEN_WIDTH, 28, HEADER_BG);

    tft.setTextSize(2);
    tft.setTextColor(HEADER_TXT);
    tft.setTextWrap(false);

    tft.getTextBounds(
        PROJECT_NAME,
        0, 0,
        &textX, &textY,
        &textW, &textH
    );

    tft.setCursor(
        (SCREEN_WIDTH - textW) / 2 - textX,
        (28 - textH) / 2 - textY
    );

    tft.print(PROJECT_NAME);

    tft.drawFastHLine(
        0, 28,
        SCREEN_WIDTH,
        HEADER_LGN
    );

    Serial.println("[HEADER] COMPLETE");
}


// =====================================================
// NETWORK STATUS
// =====================================================

void displayNetworkStatus() {

    tft.fillRect(
        0, 49,
        SCREEN_WIDTH, 55,
        COLOR_BACKGROUND
    );

    tft.setTextSize(1);
    tft.setTextWrap(false);

    if (WiFi.status() == WL_CONNECTED) {

        tft.setTextColor(0x07E0);

        tft.setCursor(10, 51);
        tft.print("WIFI: CONNECTED");

        // SSID

        tft.setTextColor(COLOR_FOREGROUND);
        tft.setCursor(10, 64);
        tft.print("SSID: ");

        String ssid = WiFi.SSID();

        if (ssid.length() > 29) {
            ssid = ssid.substring(0, 29);
        }

        tft.print(ssid);

        // IP ADDRESS

        IPAddress ip = WiFi.localIP();

        char ipText[16];

        snprintf(
            ipText,
            sizeof(ipText),
            "%u.%u.%u.%u",
            ip[0], ip[1], ip[2], ip[3]
        );

        tft.setCursor(10, 77);
        tft.print("IP: ");
        tft.print(ipText);

        // SIGNAL

        tft.setCursor(10, 90);
        tft.print("RSSI: ");
        tft.print(WiFi.RSSI());
        tft.print(" dBm");

    } else {

        tft.setTextColor(0xF800);

        tft.setCursor(10, 51);
        tft.print("WIFI: DISCONNECTED");

        tft.setTextColor(COLOR_FOREGROUND);

        tft.setCursor(10, 64);
        tft.print("SSID: --");

        tft.setCursor(10, 77);
        tft.print("IP: --");

        tft.setCursor(10, 90);
        tft.print("RSSI: --");
    }
}


// =====================================================
// SYSTEM STATUS
// =====================================================

void displaySystemStatus() {

    Serial.println("[SYSTEM] Drawing firmware version");

    tft.fillRect(
        0, 32,
        SCREEN_WIDTH, 14,
        COLOR_BACKGROUND
    );

    tft.setTextSize(1);
    tft.setTextColor(COLOR_ACCENT);
    tft.setCursor(10, 35);

    tft.print("FIRMWARE VERSION: ");
    tft.print(PROJECT_VERSION);

    displayNetworkStatus();
}


// =====================================================
// MAIN SCREEN BUTTONS
// =====================================================

static const char* MAIN_BUTTON_LABELS[] = {
    "DISPLAY TEST",
    "WiFi CONFIG",
    "SYSTEM INFO",
    "OTHER TESTS"
};

static const int16_t MAIN_BUTTON_Y[] = {
    115,
    158,
    201,
    244
};

static const int16_t MAIN_BUTTON_X = 15;
static const int16_t MAIN_BUTTON_W = 210;
static const int16_t MAIN_BUTTON_H = 34;


// =====================================================
// MAIN BUTTON DETECTION
// =====================================================

int8_t displayMainButtonAt(int16_t x, int16_t y) {

    for (uint8_t i = 0; i < 4; i++) {

        if (
            x >= MAIN_BUTTON_X &&
            x < MAIN_BUTTON_X + MAIN_BUTTON_W &&
            y >= MAIN_BUTTON_Y[i] &&
            y < MAIN_BUTTON_Y[i] + MAIN_BUTTON_H
        ) {
            return i;
        }
    }

    return -1;
}


// =====================================================
// MAIN BUTTON DRAWING
// =====================================================

void displayMainButtonDraw(uint8_t index, bool pressed) {

    if (index >= 4) return;

    uint16_t background = pressed
        ? COLOR_ACCENT
        : COLOR_BUTTON;

    uint16_t foreground = pressed
        ? COLOR_BACKGROUND
        : COLOR_FOREGROUND;

    tft.fillRoundRect(
        MAIN_BUTTON_X,
        MAIN_BUTTON_Y[index],
        MAIN_BUTTON_W,
        MAIN_BUTTON_H,
        5,
        background
    );

    tft.drawRoundRect(
        MAIN_BUTTON_X,
        MAIN_BUTTON_Y[index],
        MAIN_BUTTON_W,
        MAIN_BUTTON_H,
        5,
        COLOR_ACCENT
    );

    tft.setTextColor(foreground);
    tft.setTextSize(1);

    tft.setCursor(
        65,
        MAIN_BUTTON_Y[index] + 13
    );

    tft.print(MAIN_BUTTON_LABELS[index]);
}


// =====================================================
// DRAW ALL MAIN BUTTONS
// =====================================================

void displayMainButtons() {

    Serial.println("[BUTTONS] START");

    for (uint8_t i = 0; i < 4; i++) {

        Serial.print("[BUTTONS] Drawing button ");
        Serial.println(i);

        displayMainButtonDraw(i, false);
    }

    Serial.println("[BUTTONS] COMPLETE");
}


// =====================================================
// FOOTER
// =====================================================

void displayFooter() {

    Serial.println("[FOOTER] START");

    tft.drawFastHLine(
        0, 294,
        SCREEN_WIDTH,
        COLOR_ACCENT
    );

    tft.setTextColor(COLOR_ACCENT);
    tft.setTextSize(1);
    tft.setCursor(58, 305);

    tft.print("3x0c3t - 2026");

    Serial.println("[FOOTER] COMPLETE");
}


// =====================================================
// MAIN SCREEN RENDERING
// =====================================================

void displayMainScreen() {

    Serial.println("================================");
    Serial.println("[SCREEN] MAIN SCREEN START");
    Serial.println("================================");

    // CLEAR SCREEN

    Serial.println("[SCREEN] Clear START");

    tft.fillScreen(COLOR_BACKGROUND);

    Serial.println("[SCREEN] Clear COMPLETE");

    // HEADER + SYSTEM STATUS

    Serial.println("[SCREEN] Header START");

    displayHeader();
    displaySystemStatus();

    Serial.println("[SCREEN] Header COMPLETE");

    // BUTTONS

    Serial.println("[SCREEN] Buttons START");

    displayMainButtons();

    Serial.println("[SCREEN] Buttons COMPLETE");

    // FOOTER

    Serial.println("[SCREEN] Footer START");

    displayFooter();

    Serial.println("[SCREEN] Footer COMPLETE");

    Serial.println("================================");
    Serial.println("[SCREEN] Main screen completed");
    Serial.println("================================");
}


// =====================================================
// WIFI SCREEN CONFIGURATION
// =====================================================

#define WIFI_SCAN_X       155
#define WIFI_SCAN_Y       49
#define WIFI_SCAN_W       70
#define WIFI_SCAN_H       28

#define WIFI_BACK_X       15
#define WIFI_BACK_Y       264
#define WIFI_BACK_W       210
#define WIFI_BACK_H       26

#define WIFI_LIST_X       10
#define WIFI_LIST_Y       91
#define WIFI_ROW_H        33
#define WIFI_VISIBLE_ROWS 5


// =====================================================
// WIFI SCREEN STATUS
// =====================================================

static void displayWifiStatus() {

    tft.fillRect(
        0, 32,
        SCREEN_WIDTH, 16,
        COLOR_BACKGROUND
    );

    tft.setTextSize(1);
    tft.setTextWrap(false);
    tft.setCursor(10, 36);

    if (wifiIsConnected()) {

        tft.setTextColor(0x07E0);
        tft.print("CONNECTED: ");

        tft.setTextColor(COLOR_FOREGROUND);
        tft.print(wifiGetSSID());

    } else if (wifiGetState() == WIFI_STATE_CONNECTING) {

        tft.setTextColor(0xFFE0);
        tft.print("CONNECTING...");

    } else {

        tft.setTextColor(0xF800);
        tft.print("DISCONNECTED");
    }
}


// =====================================================
// WIFI BUTTON DRAWING
// =====================================================

static void displayWifiButton(
    int16_t x,
    int16_t y,
    int16_t w,
    int16_t h,
    const char* label
) {

    tft.fillRoundRect(
        x, y, w, h,
        5,
        COLOR_BUTTON
    );

    tft.drawRoundRect(
        x, y, w, h,
        5,
        COLOR_ACCENT
    );

    tft.setTextSize(1);
    tft.setTextColor(COLOR_FOREGROUND);
    tft.setTextWrap(false);

    int16_t tx;
    int16_t ty;
    uint16_t tw;
    uint16_t th;

    tft.getTextBounds(
        label,
        0, 0,
        &tx, &ty,
        &tw, &th
    );

    tft.setCursor(
        x + (w - tw) / 2 - tx,
        y + (h - th) / 2 - ty
    );

    tft.print(label);
}


// =====================================================
// WIFI NETWORK LIST
// =====================================================

void displayWifiRefreshNetworks() {

    tft.fillRect(
        0,
        WIFI_LIST_Y,
        SCREEN_WIDTH,
        WIFI_BACK_Y - WIFI_LIST_Y - 4,
        COLOR_BACKGROUND
    );

    tft.setTextSize(1);
    tft.setTextWrap(false);

    // SCANNING

    if (wifiIsScanning()) {

        tft.setTextColor(COLOR_ACCENT);
        tft.setCursor(35, 145);
        tft.print("SCANNING NETWORKS...");

        return;
    }

    // NETWORK COUNT

    uint8_t count = wifiGetNetworkCount();

    if (count == 0) {

        tft.setTextColor(0xF800);
        tft.setCursor(45, 145);
        tft.print("NO NETWORK FOUND");

        return;
    }

    uint8_t visible = (count < WIFI_VISIBLE_ROWS)
        ? count
        : WIFI_VISIBLE_ROWS;

    // DRAW NETWORKS

    for (uint8_t i = 0; i < visible; i++) {

        const WifiNetwork* network = wifiGetNetwork(i);

        if (network == nullptr) continue;

        int16_t y = WIFI_LIST_Y + i * WIFI_ROW_H;

        tft.drawRoundRect(
            WIFI_LIST_X,
            y,
            220,
            29,
            3,
            COLOR_BORDER
        );

        // SSID

        tft.setTextColor(COLOR_FOREGROUND);
        tft.setCursor(16, y + 5);

        if (network->ssid[0] == '\0') {

            tft.print("<HIDDEN>");

        } else {

            char label[22];

            strncpy(label, network->ssid, 20);
            label[20] = '\0';

            tft.print(label);
        }

        // SIGNAL

        tft.setTextColor(COLOR_ACCENT);
        tft.setCursor(16, y + 17);

        tft.print(network->rssi);
        tft.print(" dBm");

        // SECURITY

        tft.setCursor(165, y + 17);

        tft.setTextColor(
            network->secure ? 0xFFE0 : 0x07E0
        );

        tft.print(
            network->secure ? "LOCK" : "OPEN"
        );
    }

    // MORE NETWORKS

    if (count > WIFI_VISIBLE_ROWS) {

        tft.setTextColor(COLOR_ACCENT);
        tft.setCursor(150, 260);

        tft.print("+");
        tft.print(count - WIFI_VISIBLE_ROWS);
        tft.print(" MORE");
    }
}


// =====================================================
// WIFI SCREEN RENDERING
// =====================================================

void displayWifiScreen() {

    Serial.println("[WIFI SCREEN] START");

    tft.fillScreen(COLOR_BACKGROUND);

    displayHeader();
    displayWifiStatus();

    // SCAN BUTTON

    displayWifiButton(
        WIFI_SCAN_X,
        WIFI_SCAN_Y,
        WIFI_SCAN_W,
        WIFI_SCAN_H,
        "SCAN"
    );

    // NETWORK LIST

    displayWifiRefreshNetworks();

    // BACK BUTTON

    displayWifiButton(
        WIFI_BACK_X,
        WIFI_BACK_Y,
        WIFI_BACK_W,
        WIFI_BACK_H,
        "BACK"
    );

    displayFooter();

    Serial.println("[WIFI SCREEN] COMPLETE");
}


// =====================================================
// WIFI BUTTON DETECTION
// =====================================================

int8_t displayWifiButtonAt(int16_t x, int16_t y) {

    // SCAN

    if (
        x >= WIFI_SCAN_X &&
        x < WIFI_SCAN_X + WIFI_SCAN_W &&
        y >= WIFI_SCAN_Y &&
        y < WIFI_SCAN_Y + WIFI_SCAN_H
    ) {
        return 0;
    }

    // BACK

    if (
        x >= WIFI_BACK_X &&
        x < WIFI_BACK_X + WIFI_BACK_W &&
        y >= WIFI_BACK_Y &&
        y < WIFI_BACK_Y + WIFI_BACK_H
    ) {
        return 1;
    }

    return -1;
}


// =====================================================
// WIFI NETWORK DETECTION
// =====================================================

int8_t displayWifiNetworkAt(int16_t x, int16_t y) {

    if (x < WIFI_LIST_X || x >= 230) {
        return -1;
    }

    for (uint8_t i = 0; i < WIFI_VISIBLE_ROWS; i++) {

        int16_t rowY = WIFI_LIST_Y + i * WIFI_ROW_H;

        if (
            y >= rowY &&
            y < rowY + 29 &&
            i < wifiGetNetworkCount()
        ) {
            return i;
        }
    }

    return -1;
}