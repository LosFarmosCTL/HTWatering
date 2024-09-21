#include <Adafruit_ADS1X15.h>

#define FLOW_SENSOR 0
#define MOISTURE_SENSOR 1

#define ADC_ADDR 0x49

class ADC
{
private:
  Adafruit_ADS1115 ads;
  int16_t read(uint8_t channel);

public:
  bool begin();

  int16_t readFlow();
  int16_t readMoisture();
};