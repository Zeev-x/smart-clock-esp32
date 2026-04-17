#pragma once
#include "config.h"
#include <Adafruit_SSD1306.h>

#define OLED_BIG (SCREEN_HEIGHT == 64)

extern Adafruit_SSD1306 display;

void initDisplay();
void centerText(const char* text, int y, int size=1);
void showText(const char* text, int xdelay, int size=1);