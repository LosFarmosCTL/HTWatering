#include <PCF8574.h>

#define VALVE_PIN P0

class Relay
{
private:
  PCF8574 pcf8574 = PCF8574(0x23);

public:
  bool begin();

  void openValve();
  void closeValve();
  bool isValveOpen();
};