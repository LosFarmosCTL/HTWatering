#include "rtc.hpp"

bool RTC::begin()
{
  if (URTCLIB_WIRE.begin())
  {
    rtc.set_12hour_mode(false);

    return true;
  }

  return false;
}

String RTC::currentTimeFormatted()
{
  rtc.refresh();

  return String(rtc.hour()) + ":" + String(rtc.minute()) + ":" + String(rtc.second());
}

String RTC::currentDateFormatted()
{
  rtc.refresh();

  return String(rtc.day()) + "/" + String(rtc.month()) + "/" + String(rtc.year());
}

int8_t RTC::getTemperature()
{
  rtc.refresh();

  return rtc.temp() / 100;
}