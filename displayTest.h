#ifndef DISPLAY_TEST_H
#define DISPLAY_TEST_H

#include <Arduino.h>

// DISPLAY TEST MODULE

void displayTestShow();
void displayTestExit();

bool displayTestIsActive();

// Coordinates must be calibrated screen coordinates.
void displayTestHandleTouch(int16_t x, int16_t y);

#endif
