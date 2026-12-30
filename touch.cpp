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
// SPI DEVICE SELECTION
// =====================================================

static void touchSelect() {

    digitalWrite(TFT_CS, HIGH);
    digitalWrite(TOUCH_CS, LOW);
}

static void touchDeselect() {

    digitalWrite(TOUCH_CS, HIGH);
}

// =====================================================
// INITIALISATION
// =====================================================

void touchInit() {

    pinMode(TFT_CS, OUTPUT);
    pinMode(TOUCH_CS, OUTPUT);

    digitalWrite(TFT_CS, HIGH);
    digitalWrite(TOUCH_CS, HIGH);

    touch.begin();

    touch.setRotation(TFT_ROTATION);

    Serial.println("[TOUCH] XPT2046 initialized");
}

// =====================================================
// TOUCH DETECTION
// =====================================================

bool touchAvailable() {

    touchSelect();

    bool detected = touch.touched();

    touchDeselect();

    return detected;
}

// =====================================================
// RAW COORDINATES
// =====================================================

bool touchReadRaw(
    int16_t &x,
    int16_t &y
) {

    touchSelect();

    bool detected = touch.touched();

    if (!detected) {

        touchDeselect();

        return false;
    }

    TS_Point point = touch.getPoint();

    touchDeselect();

    x = point.x;
    y = point.y;

    return true;
}