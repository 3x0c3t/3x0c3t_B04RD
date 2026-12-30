#ifndef CALIBRATION_H
#define CALIBRATION_H

#include <Arduino.h>

struct TouchCalibration {

    uint32_t magic;
    uint16_t version;

    int16_t rawLeft;
    int16_t rawRight;

    int16_t rawTop;
    int16_t rawBottom;

    uint32_t checksum;
};

bool calibrationLoad();
bool calibrationSave();
bool calibrationRun();
bool calibrationIsValid();

void calibrationApply(
    int16_t rawX,
    int16_t rawY,
    int16_t &screenX,
    int16_t &screenY
);

#endif
