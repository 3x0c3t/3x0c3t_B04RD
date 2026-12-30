#include <Arduino.h>
#include <EEPROM.h>

#include "config.h"
#include "display.h"
#include "touch.h"
#include "calibration.h"

// =====================================================
// CALIBRATION DATA
// =====================================================

static TouchCalibration calibration;
static bool calibrationLoaded = false;

// =====================================================
// CHECKSUM
// =====================================================

static uint32_t calculateChecksum(
    const TouchCalibration &data
) {
    uint32_t value = data.magic;

    value ^= data.version;
    value ^= (uint16_t)data.rawLeft;
    value ^= (uint16_t)data.rawRight;
    value ^= (uint16_t)data.rawTop;
    value ^= (uint16_t)data.rawBottom;

    return value;
}

// =====================================================
// VALIDATION
// =====================================================

bool calibrationIsValid() {

    if (!calibrationLoaded) {
        return false;
    }

    if (calibration.magic != CALIBRATION_MAGIC) {
        return false;
    }

    if (calibration.version != CALIBRATION_VERSION) {
        return false;
    }

    if (calibration.checksum != calculateChecksum(calibration)) {
        return false;
    }

    if (abs(calibration.rawRight - calibration.rawLeft) < 300) {
        return false;
    }

    if (abs(calibration.rawBottom - calibration.rawTop) < 300) {
        return false;
    }

    return true;
}

// =====================================================
// EEPROM LOAD
// =====================================================

bool calibrationLoad() {

    EEPROM.begin(EEPROM_SIZE);

    EEPROM.get(0, calibration);

    calibrationLoaded = true;

    if (calibrationIsValid()) {

        Serial.println("[CALIBRATION] Valid calibration found");

        Serial.print("[CALIBRATION] RAW LEFT: ");
        Serial.println(calibration.rawLeft);

        Serial.print("[CALIBRATION] RAW RIGHT: ");
        Serial.println(calibration.rawRight);

        Serial.print("[CALIBRATION] RAW TOP: ");
        Serial.println(calibration.rawTop);

        Serial.print("[CALIBRATION] RAW BOTTOM: ");
        Serial.println(calibration.rawBottom);

        return true;
    }

    calibrationLoaded = false;

    Serial.println("[CALIBRATION] No valid calibration");

    return false;
}

// =====================================================
// EEPROM SAVE
// =====================================================

bool calibrationSave() {

    calibration.magic = CALIBRATION_MAGIC;
    calibration.version = CALIBRATION_VERSION;

    calibration.checksum = calculateChecksum(calibration);

    EEPROM.put(0, calibration);

    if (!EEPROM.commit()) {

        Serial.println("[CALIBRATION] EEPROM SAVE ERROR");

        calibrationLoaded = false;

        return false;
    }

    calibrationLoaded = true;

    Serial.println("[CALIBRATION] Saved successfully");

    return true;
}

// =====================================================
// DRAW TARGET
// =====================================================

static void drawTarget(
    int16_t x,
    int16_t y,
    uint8_t number
) {

    tft.fillScreen(COLOR_BACKGROUND);

    tft.setTextColor(COLOR_FOREGROUND);
    tft.setTextSize(2);

    tft.setCursor(35, 30);
    tft.println("CALIBRATION");

    tft.setTextSize(1);

    tft.setCursor(85, 60);
    tft.print("POINT ");
    tft.print(number);
    tft.print(" / 5");

    // Target

    tft.drawCircle(x, y, 15, COLOR_ACCENT);
    tft.drawCircle(x, y, 5, COLOR_FOREGROUND);

    tft.drawFastHLine(
        x - 20, y, 40, COLOR_ACCENT
    );

    tft.drawFastVLine(
        x, y - 20, 40, COLOR_ACCENT
    );

    tft.setTextColor(COLOR_ACCENT);

    tft.setCursor(55, 275);
    tft.print("TOUCH THE TARGET");
}

// =====================================================
// WAIT FOR RELEASE
// =====================================================

static void waitForRelease() {

    unsigned long start = millis();

    while (touchAvailable()) {

        if (millis() - start > 5000) {
            break;
        }

        delay(10);
    }

    delay(200);
}

// =====================================================
// CAPTURE RAW POINT
// =====================================================

static bool capturePoint(
    int16_t &rawX,
    int16_t &rawY
) {

    unsigned long start = millis();

    // Wait for touch

    while (!touchAvailable()) {

        if (millis() - start > CALIBRATION_TIMEOUT) {

            Serial.println("[CALIBRATION] TIMEOUT");

            return false;
        }

        delay(10);
    }

    // Collect samples

    long sumX = 0;
    long sumY = 0;

    uint8_t count = 0;

    while (touchAvailable() && count < CALIBRATION_SAMPLES) {

        int16_t x;
        int16_t y;

        if (touchReadRaw(x, y)) {

            sumX += x;
            sumY += y;

            count++;
        }

        delay(10);
    }

    waitForRelease();

    if (count == 0) {
        return false;
    }

    rawX = sumX / count;
    rawY = sumY / count;

    Serial.print("[CALIBRATION] RAW X: ");
    Serial.print(rawX);

    Serial.print(" | RAW Y: ");
    Serial.println(rawY);

    return true;
}

// =====================================================
// APPLY CALIBRATION
// =====================================================

void calibrationApply(
    int16_t rawX,
    int16_t rawY,
    int16_t &screenX,
    int16_t &screenY
) {

    if (!calibrationLoaded) {

        screenX = 0;
        screenY = 0;

        return;
    }

    screenX = constrain(
        map(
            rawX,
            calibration.rawLeft,
            calibration.rawRight,
            CALIBRATION_MARGIN,
            SCREEN_WIDTH - CALIBRATION_MARGIN
        ),
        0,
        SCREEN_WIDTH - 1
    );

    screenY = constrain(
        map(
            rawY,
            calibration.rawTop,
            calibration.rawBottom,
            CALIBRATION_MARGIN,
            SCREEN_HEIGHT - CALIBRATION_MARGIN
        ),
        0,
        SCREEN_HEIGHT - 1
    );
}

// =====================================================
// CALIBRATION PROCEDURE
// =====================================================

bool calibrationRun() {

    Serial.println();
    Serial.println("================================");
    Serial.println("[CALIBRATION] START");
    Serial.println("================================");

    int16_t rawX[5];
    int16_t rawY[5];

    // Five calibration positions

    const int16_t targetX[5] = {
        CALIBRATION_MARGIN,
        SCREEN_WIDTH - CALIBRATION_MARGIN,
        SCREEN_WIDTH - CALIBRATION_MARGIN,
        CALIBRATION_MARGIN,
        SCREEN_WIDTH / 2
    };

    const int16_t targetY[5] = {
        CALIBRATION_MARGIN,
        CALIBRATION_MARGIN,
        SCREEN_HEIGHT - CALIBRATION_MARGIN,
        SCREEN_HEIGHT - CALIBRATION_MARGIN,
        SCREEN_HEIGHT / 2
    };

    // Capture five points

    for (uint8_t i = 0; i < 5; i++) {

        drawTarget(
            targetX[i],
            targetY[i],
            i + 1
        );

        if (!capturePoint(rawX[i], rawY[i])) {

            calibrationLoaded = false;

            Serial.println("[CALIBRATION] FAILED");

            return false;
        }
    }

    // Calculate horizontal limits

    calibration.rawLeft =
        (rawX[0] + rawX[3]) / 2;

    calibration.rawRight =
        (rawX[1] + rawX[2]) / 2;

    // Calculate vertical limits

    calibration.rawTop =
        (rawY[0] + rawY[1]) / 2;

    calibration.rawBottom =
        (rawY[2] + rawY[3]) / 2;

    // Check raw ranges

    if (
        abs(calibration.rawRight - calibration.rawLeft) < 300 ||
        abs(calibration.rawBottom - calibration.rawTop) < 300
    ) {

        Serial.println("[CALIBRATION] INVALID RAW RANGE");

        calibrationLoaded = false;

        return false;
    }

    // Validate fifth point

    calibrationLoaded = true;

    int16_t centerX;
    int16_t centerY;

    calibrationApply(
        rawX[4],
        rawY[4],
        centerX,
        centerY
    );

    Serial.print("[CALIBRATION] CENTER X: ");
    Serial.println(centerX);

    Serial.print("[CALIBRATION] CENTER Y: ");
    Serial.println(centerY);

    if (
        abs(centerX - SCREEN_WIDTH / 2) > CALIBRATION_TOLERANCE ||
        abs(centerY - SCREEN_HEIGHT / 2) > CALIBRATION_TOLERANCE
    ) {

        Serial.println("[CALIBRATION] CENTER VALIDATION FAILED");

        calibrationLoaded = false;

        return false;
    }

    // Save calibration

    if (!calibrationSave()) {

        calibrationLoaded = false;

        return false;
    }

    // Success screen

    tft.fillScreen(COLOR_BACKGROUND);

    tft.setTextColor(COLOR_ACCENT);
    tft.setTextSize(2);

    tft.setCursor(35, 130);
    tft.println("CALIBRATED!");

    tft.setTextColor(COLOR_FOREGROUND);
    tft.setTextSize(1);

    tft.setCursor(55, 165);
    tft.println("Calibration saved");

    delay(1500);

    Serial.println("[CALIBRATION] COMPLETE");

    return true;
}
