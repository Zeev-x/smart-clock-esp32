#pragma once

#include <ThreeWire.h>
#include <RtcDS1302.h>

extern RtcDS1302<ThreeWire> Rtc;

void initClock();
void showClock();