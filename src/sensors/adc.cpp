#include "adc.hpp"

bool ADC::begin()
{
  return ads.begin(ADC_ADDR);
}

int16_t ADC::readFlow()
{
  return read(FLOW_SENSOR);
}

int16_t ADC::readMoisture()
{
  return read(MOISTURE_SENSOR);
}

int16_t ADC::read(uint8_t channel)
{
  return ads.readADC_SingleEnded(channel);
}