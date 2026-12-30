#include "config.h"
#include "touch.h"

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