#include "config.h"
#include "sensor.h"
#include "display.h"

Adafruit_BMP280 bmp;

void initSensor() {
  if (!bmp.begin(0x76)) {
    if(OLED_BIG) {
      showText("BMP280 NOT FOUND!", 0, 2);
    }
    else {
      showText("BMP280 NOT FOUND!", 0, 1);
    }
    display.display();
    while (1);
  }
}

void showSensorData() {
  float suhu = bmp.readTemperature();
  float tekanan = bmp.readPressure() / 100.0F;
  float ketinggian = bmp.readAltitude(SEALEVELPRESSURE_HPA);

  display.clearDisplay();

  char suhuStr[16];
  sprintf(suhuStr, "%.1fC", suhu);

  char tekStr[16];
  sprintf(tekStr, "%.0fhPa", tekanan);

  char altStr[20];
  sprintf(altStr, "%.1f Mdpl", ketinggian);

  int topY = OLED_BIG ? 10 : 0;
  int midY = OLED_BIG ? 30 : 16;

  // Suhu kiri
  display.setTextSize(1);
  display.setCursor(0, topY);
  display.print(suhuStr);

  // Tekanan kanan
  int16_t x1, y1;
  uint16_t w, h;
  display.getTextBounds(tekStr, 0, 0, &x1, &y1, &w, &h);
  display.setCursor(SCREEN_WIDTH - w, topY);
  display.print(tekStr);

  // Altitude (dibesarkan biar jadi fokus)
  centerText(altStr, midY, 2);

  display.display();
}