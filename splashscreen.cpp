#include <Arduino.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>

#include "config.h"
#include "display.h"
#include "splashscreen.h"

#include "splash_logo.h"
#include "splash_slogan.h"

// =====================================================
// SPLASHSCREEN
// =====================================================

void splashscreenShow() {

    tft.fillScreen(COLOR_BACKGROUND);

    // ESPACEMENT
    const int16_t gap = 10;

    // DIMENSIONS
    const int16_t contentHeight =
        SPLASHLOGO565_HEIGHT +
        gap +
        SPLASHSLOGAN565_HEIGHT;

    // POSITION HORIZONTALE
    const int16_t logoX =
        (SCREEN_WIDTH - SPLASHLOGO565_WIDTH) / 2;

    const int16_t sloganX =
        (SCREEN_WIDTH - SPLASHSLOGAN565_WIDTH) / 2;

    // POSITION VERTICALE
    const int16_t topY =
        (SCREEN_HEIGHT - contentHeight) / 2;

    const int16_t logoY = topY;

    const int16_t sloganY =
        logoY + SPLASHLOGO565_HEIGHT + gap;

    // LOGO
    tft.drawRGBBitmap(
        logoX,
        logoY,
        splashLogo565,
        SPLASHLOGO565_WIDTH,
        SPLASHLOGO565_HEIGHT
    );

    // SLOGAN
    tft.drawRGBBitmap(
        sloganX,
        sloganY,
        splashSlogan565,
        SPLASHSLOGAN565_WIDTH,
        SPLASHSLOGAN565_HEIGHT
    );

    // DUREE D'AFFICHAGE
    delay(SPLASH_DURATION);
}