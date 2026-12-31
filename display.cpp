#include "config.h"
#include "display.h"
#include <ESP8266WiFi.h>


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

    tft.drawFastHLine(
        20, 190, 200, COLOR_ACCENT
    );

    tft.setTextSize(1);
    tft.setTextColor(COLOR_FOREGROUND);

    tft.setCursor(65, 205);
    tft.println("M4K3 W1TH L0VE");

    Serial.println("[DISPLAY] SplashScreen COMPLETE");

    delay(SPLASH_DURATION);
}

// =====================================================
// MAIN_SCREEN
// =====================================================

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

        tft.setTextColor(0x07E0); // GREEN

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

        tft.setTextColor(0xF800); // RED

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
// BUTTONS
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


// ---------------------------------------------
// BUTTON DETECTION
// ---------------------------------------------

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


// ---------------------------------------------
// BUTTON DRAWING
// ---------------------------------------------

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


// ---------------------------------------------
// DRAW ALL BUTTONS
// ---------------------------------------------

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


    // ---------------------------------------------
    // CLEAR SCREEN
    // ---------------------------------------------

    Serial.println("[SCREEN] Clear START");

    tft.fillScreen(COLOR_BACKGROUND);

    Serial.println("[SCREEN] Clear COMPLETE");


    // ---------------------------------------------
    // HEADER
    // Title + WiFi + Signal
    // ---------------------------------------------

    Serial.println("[SCREEN] Header START");

    displayHeader();

    displaySystemStatus();

    Serial.println("[SCREEN] Header COMPLETE");


    // ---------------------------------------------
    // BUTTONS
    // ---------------------------------------------

    Serial.println("[SCREEN] Buttons START");

    displayMainButtons();

    Serial.println("[SCREEN] Buttons COMPLETE");


    // ---------------------------------------------
    // FOOTER
    // ---------------------------------------------

    Serial.println("[SCREEN] Footer START");

    displayFooter();

    Serial.println("[SCREEN] Footer COMPLETE");


    // ---------------------------------------------
    // COMPLETE
    // ---------------------------------------------

    Serial.println("================================");
    Serial.println("[SCREEN] Main screen completed");
    Serial.println("================================");
}