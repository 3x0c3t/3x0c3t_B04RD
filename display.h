#ifndef DISPLAY_H
#define DISPLAY_H

#include <Arduino.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>

extern Adafruit_ILI9341 tft;

// DISPLAY INITIALIZATION
void displayInit();

// DISPLAY DIAGNOSTICS
void displayTestColors();

// DISPLAY SCREENS
void displayMainScreen();
void displayHeader();
void displaySystemStatus();
void displayNetworkStatus();
void displayFooter();

// MAIN SCREEN BUTTONS
int8_t displayMainButtonAt(int16_t x, int16_t y);
void displayMainButtonDraw(uint8_t index, bool pressed);

#endif