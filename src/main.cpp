#include <Arduino.h>
#include "display.h"
#include "sensor.h"
#include "clock.h"
#include "server.h"

#define BOOT_PIN 0

bool lastButtonState = HIGH;
unsigned long pressStartTime = 0;
bool longPressHandled = false;

bool showSensor = false;
unsigned long sensorStartTime = 0;

void setup() {
  Serial.begin(115200);
  pinMode(BOOT_PIN, INPUT_PULLUP);

  initDisplay();
  initClock();
  initSensor();

  display.clearDisplay();
  if(OLED_BIG) {
    centerText("Reyette", 20, 2);
    centerText("Project v1.0", 40, 1);
  } else {
    centerText("Reyette project", 16, 1);
  }
  display.display();
  delay(2000);
}

void loop() {

  bool buttonState = digitalRead(BOOT_PIN);

  if (buttonState == LOW && lastButtonState == HIGH) {
    pressStartTime = millis();
    longPressHandled = false;
  }

  if (buttonState == LOW && !longPressHandled &&
      millis() - pressStartTime > 2000) {

    if (isPortalActive()) stopPortal();
    else startPortal();

    longPressHandled = true;
  }

  if (buttonState == HIGH && lastButtonState == LOW) {
    if (!longPressHandled) {
      showSensor = true;
      sensorStartTime = millis();
    }
  }

  lastButtonState = buttonState;

  if (showSensor) {
    showSensorData();

    if (millis() - sensorStartTime > 5000) {
      showSensor = false;
    }
  } else {
    showClock();
  }

  handleServer();

  delay(100);
}