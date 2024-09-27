#include <Arduino.h>

#include "clock/RTC.hpp"
#include "lorawan/LoRaWAN.hpp"
#include "lorawan/TTNEncoder.hpp"
#include "relay/relay.hpp"
#include "sensors/adc.hpp"

#include "credentials.hpp"

#define DebugSerial Serial

LoRaWAN loRaWAN;
TTNEncoder ttnEncoder;

RTC rtc;
Relay relay;
ADC adc;