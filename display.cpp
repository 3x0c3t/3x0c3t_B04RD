#include "config.h"
#include "display.h"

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

    delay(SPLASH_DURATION);
}


// =====================================================
// DISPLAY RGB DIAGNOSTIC
// =====================================================

void displayTestColors() {

    Serial.println("[DISPLAY TEST] RED");

    tft.fillScreen(ILI9341_RED);
    delay(1000);


    Serial.println("[DISPLAY TEST] GREEN");

    tft.fillScreen(ILI9341_GREEN);
    delay(1000);


    Serial.println("[DISPLAY TEST] BLUE");

    tft.fillScreen(ILI9341_BLUE);
    delay(1000);


    Serial.println("[DISPLAY TEST] BLACK");

    tft.fillScreen(ILI9341_BLACK);
    delay(1000);


    Serial.println("[DISPLAY TEST] Completed");
}


// =====================================================
// HEADER
// =====================================================

void displayHeader() {

    int16_t textX;
    int16_t textY;
    uint16_t textW;
    uint16_t textH;


    // ---------------------------------------------
    // HEADER BACKGROUND
    // ---------------------------------------------

    tft.fillRect(
        0, 0,
        SCREEN_WIDTH, 28,
        HEADER_BG
    );


    // ---------------------------------------------
    // HEADER TITLE - CENTERED
    // ---------------------------------------------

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


    // ---------------------------------------------
    // HEADER BOTTOM LINE
    // ---------------------------------------------

    tft.drawFastHLine(
        0, 28,
        SCREEN_WIDTH,
        HEADER_LGN
    );


    // ---------------------------------------------
    // STATUS BACKGROUND
    // ---------------------------------------------

    tft.fillRect(
        0, 29,
        SCREEN_WIDTH, 39,
        COLOR_BACKGROUND
    );


    // ---------------------------------------------
    // WIFI STATUS - CENTERED
    // ---------------------------------------------

    tft.setTextSize(1);
    tft.setTextColor(COLOR_FOREGROUND);

    const char* wifiStatus = "WiFi: NOT CONNECTED";

    tft.getTextBounds(
        wifiStatus,
        0, 0,
        &textX, &textY,
        &textW, &textH
    );

    tft.setCursor(
        (SCREEN_WIDTH - textW) / 2 - textX,
        36
    );

    tft.print(wifiStatus);


    // ---------------------------------------------
    // SIGNAL STATUS - CENTERED
    // ---------------------------------------------

    const char* signalStatus = "Signal: ---";

    tft.getTextBounds(
        signalStatus,
        0, 0,
        &textX, &textY,
        &textW, &textH
    );

    tft.setCursor(
        (SCREEN_WIDTH - textW) / 2 - textX,
        50
    );

    tft.print(signalStatus);
}


// =====================================================
// FOOTER
// =====================================================

void displayFooter() {

    tft.drawFastHLine(
        0, 294,
        SCREEN_WIDTH,
        COLOR_ACCENT
    );

    tft.setTextColor(COLOR_ACCENT);
    tft.setTextSize(1);

    tft.setCursor(58, 305);

    tft.print("3x0c3t - 2026");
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
    115, 158, 201, 244
};

static const int16_t MAIN_BUTTON_X = 15;
static const int16_t MAIN_BUTTON_W = 210;
static const int16_t MAIN_BUTTON_H = 34;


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
// MAIN SCREEN
// =====================================================

void displayMainScreen() {

    /*
    // ---------------------------------------------
    // ANCIENNE VERSION
    // CONSERVÉE POUR RÉFÉRENCE
    // ---------------------------------------------

    Serial.println("[SCREEN] Clear");

    tft.fillScreen(COLOR_BACKGROUND);

    delay(500);

    Serial.println("[SCREEN] Header");

    displayHeader();

    delay(2000);

    Serial.println("[SCREEN] Header test completed");
    */


    // ---------------------------------------------
    // CURRENT VERSION
    // ---------------------------------------------

    Serial.println("[SCREEN] Clear");

    tft.fillScreen(COLOR_BACKGROUND);

    delay(500);


    Serial.println("[SCREEN] Header");

    displayHeader();


    // ---------------------------------------------
    // FOOTER
    // ---------------------------------------------

    displayFooter();


    // ---------------------------------------------
    // BUTTONS
    // ---------------------------------------------

    for (uint8_t i = 0; i < 4; i++) {

        displayMainButtonDraw(i, false);
    }


    Serial.println("[SCREEN] Main screen completed");
}