#include <Arduino.h>

#include "clock/RTC.hpp"
#include "lorawan/LoRaWAN.hpp"
#include "lorawan/TTNEncoder.hpp"
#include "valve/valve.hpp"
#include "sensors/adc.hpp"

#include "credentials.hpp"

#define DebugSerial Serial

LoRaWAN loRaWAN;
TTNEncoder ttnEncoder;

RTC rtc;
Valve valve;
ADC adc;