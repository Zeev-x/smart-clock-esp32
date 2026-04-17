#include "config.h"
#include "display.h"

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

void initDisplay() {
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display.clearDisplay();
}

void centerText(const char* text, int y, int size) {
  int16_t x1,y1;
  uint16_t w,h;

  display.setTextSize(size);
  display.setTextColor(SSD1306_WHITE);
  display.getTextBounds(text,0,0,&x1,&y1,&w,&h);
  display.setCursor((SCREEN_WIDTH-w)/2,y);
  display.print(text);
}

void showText(const char* text, int xdelay, int size) {
  display.clearDisplay();

#if OLED_BIG
  centerText(text, 24, size);
#else
  centerText(text, 10, size);
#endif

  display.display();
  delay(xdelay);
}