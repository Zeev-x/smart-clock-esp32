#pragma once

#include <WiFi.h>
#include <WebServer.h>
#include <DNSServer.h>
#include <ThreeWire.h>
#include <RtcDS1302.h>
#include <Adafruit_BMP280.h>
#include <Wire.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64  // Chose 64 or 32 based on your display

#define SEALEVELPRESSURE_HPA (1013.25)

#define ssid "ESP32 Smart Clock"
#define password ""