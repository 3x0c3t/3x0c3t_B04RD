#include "config.h"
#include "display.h"
#include "displayTest.h"

// =====================================================
// DISPLAY TEST - CONFIGURATION
// =====================================================

#define DT_BLACK  0x0000
#define DT_WHITE  0xFFFF
#define DT_CYAN   0x07FF
#define DT_GREY   0x8410
#define DT_DGREY  0x4208
#define DT_LGREY  0xC618
#define DT_ORANGE 0xFD20
#define DT_PURPLE 0x801F
#define DT_PINK   0xF81F
#define DT_BROWN  0xA145
#define DT_NAVY   0x000F

#define DT_HEADER_H  36
#define DT_NAV_Y     275
#define DT_BUTTON_H  38

// =====================================================
// STATE
// =====================================================

enum DisplayTestPage {
    DT_COLORS = 0,
    DT_FONTS,
    DT_GEOMETRY
};

static DisplayTestPage currentPage = DT_COLORS;
static uint8_t fontGroup = 0;
static bool testActive = false;

// =====================================================
// COLORS
// =====================================================

struct TestColor {
    const char* name;
    uint16_t value;
};

static const TestColor testColors[] = {
    {"BLACK",      DT_BLACK},
    {"WHITE",      DT_WHITE},
    {"RED",        0xF800},
    {"GREEN",      0x07E0},
    {"BLUE",       0x001F},
    {"CYAN",       0x07FF},
    {"MAGENTA",    0xF81F},
    {"YELLOW",     0xFFE0},
    {"ORANGE",     DT_ORANGE},
    {"PURPLE",     DT_PURPLE},
    {"PINK",       DT_PINK},
    {"GRAY",       DT_GREY},
    {"DARK GRAY",  DT_DGREY},
    {"LIGHT GRAY", DT_LGREY},
    {"BROWN",      DT_BROWN},
    {"NAVY",       DT_NAVY}
};

static const uint8_t COLOR_COUNT =
    sizeof(testColors) / sizeof(testColors[0]);

// =====================================================
// INTERNAL FUNCTIONS
// =====================================================

static void drawHeader(const char* title) {

    tft.fillRect(0, 0, 240, DT_HEADER_H, DT_NAVY);

    tft.setTextColor(DT_WHITE);
    tft.setTextSize(2);
    tft.setCursor(8, 10);
    tft.print(title);

    tft.drawFastHLine(0, DT_HEADER_H, 240, DT_WHITE);
}

// -----------------------------------------------------

static void drawNavigation() {

    tft.fillRect(0, DT_NAV_Y, 240, 45, DT_BLACK);

    tft.drawRoundRect(5, DT_NAV_Y + 2, 70, DT_BUTTON_H, 5, DT_WHITE);
    tft.drawRoundRect(84, DT_NAV_Y + 2, 70, DT_BUTTON_H, 5, DT_WHITE);
    tft.drawRoundRect(163, DT_NAV_Y + 2, 72, DT_BUTTON_H, 5, DT_ORANGE);

    tft.setTextSize(1);
    tft.setTextColor(DT_WHITE);

    tft.setCursor(22, DT_NAV_Y + 17);
    tft.print("PREV");

    tft.setCursor(103, DT_NAV_Y + 17);
    tft.print("NEXT");

    tft.setTextColor(DT_ORANGE);
    tft.setCursor(181, DT_NAV_Y + 17);
    tft.print("BACK");
}

// -----------------------------------------------------

static void drawColors() {

    drawHeader("COLOR TEST");

    tft.fillScreen(DT_BLACK);
    drawHeader("COLOR TEST");

    const int16_t cellW = 57;
    const int16_t cellH = 51;
    const int16_t startX = 4;
    const int16_t startY = 45;

    for (uint8_t i = 0; i < COLOR_COUNT; i++) {

        uint8_t col = i % 4;
        uint8_t row = i / 4;

        int16_t x = startX + col * 58;
        int16_t y = startY + row * 53;

        tft.fillRect(x, y, cellW, cellH - 3, testColors[i].value);

        tft.drawRect(x, y, cellW, cellH - 3, DT_WHITE);

        uint16_t textColor =
            (i == 1 || i == 7 || i == 13)
            ? DT_BLACK : DT_WHITE;

        tft.setTextColor(textColor);
        tft.setTextSize(1);

        tft.setCursor(x + 3, y + 7);
        tft.print(testColors[i].name);

        tft.setCursor(x + 3, y + 25);
        tft.print("0x");

        if (testColors[i].value < 0x1000) tft.print("0");
        if (testColors[i].value < 0x0100) tft.print("0");
        if (testColors[i].value < 0x0010) tft.print("0");

        tft.print(testColors[i].value, HEX);
    }

    drawNavigation();
}

// -----------------------------------------------------

static void drawFonts() {

    drawHeader("FONT TEST");

    tft.fillScreen(DT_BLACK);
    drawHeader("FONT TEST");

    tft.setTextSize(1);
    tft.setTextColor(DT_CYAN);
    tft.setCursor(8, 43);

    if (fontGroup == 0) {
        tft.print("FONT SIZES 1 - 4");
    } else {
        tft.print("FONT SIZES 5 - 8");
    }

    for (uint8_t i = 0; i < 4; i++) {

        uint8_t fontSize = i + 1 + (fontGroup * 4);

        int16_t x = (i % 2) * 118 + 8;
        int16_t y = (i / 2) * 105 + 72;

        tft.drawRoundRect(
            x - 4, y - 7, 110, 91, 4, DT_DGREY
        );

        tft.setTextSize(1);
        tft.setTextColor(DT_ORANGE);
        tft.setCursor(x, y);
        tft.print("SIZE ");
        tft.print(fontSize);

        tft.setTextSize(fontSize);
        tft.setTextColor(DT_WHITE);
        tft.setCursor(x, y + 19);
        tft.print("A9");
    }

    drawNavigation();
}

// -----------------------------------------------------

static void drawGeometry() {

    drawHeader("GEOMETRY TEST");

    tft.fillScreen(DT_BLACK);
    drawHeader("GEOMETRY TEST");

    // PIXELS
    tft.drawPixel(12, 53, DT_WHITE);
    tft.drawPixel(14, 53, ILI9341_RED);
    tft.drawPixel(16, 53, ILI9341_GREEN);
    tft.drawPixel(18, 53, ILI9341_BLUE);

    // LINES
    tft.drawLine(10, 75, 110, 75, DT_WHITE);
    tft.drawLine(10, 80, 110, 115, ILI9341_RED);
    tft.drawLine(110, 80, 10, 115, ILI9341_GREEN);

    // RECTANGLES
    tft.drawRect(135, 55, 85, 55, DT_WHITE);
    tft.fillRect(145, 65, 30, 30, ILI9341_BLUE);
    tft.drawRoundRect(180, 65, 35, 30, 6, ILI9341_YELLOW);

    // CIRCLES
    tft.drawCircle(40, 165, 28, DT_WHITE);
    tft.fillCircle(110, 165, 25, ILI9341_RED);
    tft.drawCircle(180, 165, 28, ILI9341_CYAN);

    // TRIANGLES
    tft.drawTriangle(
        15, 235, 65, 180, 115, 235, ILI9341_GREEN
    );

    tft.fillTriangle(
        135, 235, 175, 180, 220, 235, ILI9341_MAGENTA
    );

    drawNavigation();
}

// =====================================================
// PAGE RENDERING
// =====================================================

static void drawCurrentPage() {

    switch (currentPage) {

        case DT_COLORS:
            drawColors();
            break;

        case DT_FONTS:
            drawFonts();
            break;

        case DT_GEOMETRY:
            drawGeometry();
            break;
    }
}

// =====================================================
// PUBLIC FUNCTIONS
// =====================================================

void displayTestShow() {

    Serial.println("[DISPLAY TEST] Enter");

    testActive = true;
    currentPage = DT_COLORS;
    fontGroup = 0;

    drawCurrentPage();
}

// -----------------------------------------------------

void displayTestExit() {

    Serial.println("[DISPLAY TEST] Exit");

    testActive = false;

    displayMainScreen();
}

// -----------------------------------------------------

bool displayTestIsActive() {

    return testActive;
}

// -----------------------------------------------------

void displayTestHandleTouch(int16_t x, int16_t y) {

    if (!testActive) return;

    // Only accept navigation touches.
    if (y < DT_NAV_Y) return;

    if (x >= 163) {

        displayTestExit();
        return;
    }

    if (x < 80) {

        if (currentPage == DT_GEOMETRY) {
            currentPage = DT_FONTS;
        }
        else if (currentPage == DT_FONTS) {

            if (fontGroup == 1) {
                fontGroup = 0;
            } else {
                currentPage = DT_COLORS;
            }
        }
        else {
            currentPage = DT_COLORS;
        }

        drawCurrentPage();
        return;
    }

    if (x >= 80 && x < 160) {

        if (currentPage == DT_COLORS) {
            currentPage = DT_FONTS;
        }
        else if (currentPage == DT_FONTS) {

            if (fontGroup == 0) {
                fontGroup = 1;
            } else {
                currentPage = DT_GEOMETRY;
            }
        }
        else {
            currentPage = DT_COLORS;
        }

        drawCurrentPage();
    }
}
