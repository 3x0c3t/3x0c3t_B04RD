#ifndef DISPLAY_H
#define DISPLAY_H

#include <Arduino.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>

extern Adafruit_ILI9341 tft;

void displayInit();
void displaySplash();
void displayMainScreen();
void displayHeader();
void displayFooter();

#endif