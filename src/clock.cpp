#include "config.h"
#include "clock.h"
#include "display.h"

#define RTC_CLK  13
#define RTC_DAT  12
#define RTC_RST  14

ThreeWire myWire(RTC_DAT, RTC_CLK, RTC_RST);
RtcDS1302<ThreeWire> Rtc(myWire);

void initClock() {
  Rtc.Begin();
  if (!Rtc.GetIsRunning()) Rtc.SetIsRunning(true);
}

void showClock() {
  display.clearDisplay();

  RtcDateTime now = Rtc.GetDateTime();

  char dateStr[20];
  sprintf(dateStr,"%02u/%02u/%04u",now.Day(),now.Month(),now.Year());

  char timeStr[10];
  sprintf(timeStr,"%02u:%02u:%02u",now.Hour(),now.Minute(),now.Second());

  if (OLED_BIG) {
    centerText(dateStr, 10, 1);
    centerText(timeStr, 30, 2);
  }
  else {
    centerText(dateStr, 0, 1);
    centerText(timeStr, 16, 2);
  }
  display.display();
}