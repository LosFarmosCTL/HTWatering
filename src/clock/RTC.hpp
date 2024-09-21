#include <uRTCLib.h>

class RTC
{
private:
  uRTCLib rtc = uRTCLib(0x68, URTCLIB_MODEL_DS3231);

public:
  bool begin();

  String currentTimeFormatted();
  String currentDateFormatted();

  int8_t getTemperature();
};