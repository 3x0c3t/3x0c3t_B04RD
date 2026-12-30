#ifndef TOUCH_H
#define TOUCH_H

#include <Arduino.h>
#include <XPT2046_Touchscreen.h>

// INITIALISATION
void touchInit();

// DETECTION
bool touchAvailable();

// LECTURE COORDONNEES BRUTES
bool touchReadRaw(
    int16_t &x,
    int16_t &y
);

#endif