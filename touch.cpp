#include "config.h"
#include "touch.h"

// =====================================================
// XPT2046 INSTANCE
// =====================================================

XPT2046_Touchscreen touch(
    TOUCH_CS,
    TOUCH_IRQ
);

// =====================================================
// INITIALISATION
// =====================================================

void touchInit() {

    pinMode(TOUCH_CS, OUTPUT);
    digitalWrite(TOUCH_CS, HIGH);

    // Désactivation du TFT sur le bus SPI partagé
    pinMode(TFT_CS, OUTPUT);
    digitalWrite(TFT_CS, HIGH);

    touch.begin();

    touch.setRotation(TFT_ROTATION);

    Serial.println("[TOUCH] XPT2046 initialized");
}

// =====================================================
// TOUCH DETECTION
// =====================================================

bool touchAvailable() {

    return touch.touched();
}

// =====================================================
// RAW COORDINATES
// =====================================================

bool touchReadRaw(
    int16_t &x,
    int16_t &y
) {

    if (!touch.touched()) {
        return false;
    }

    // Désactivation du TFT
    digitalWrite(TFT_CS, HIGH);

    TS_Point point = touch.getPoint();

    x = point.x;
    y = point.y;

    return true;
}