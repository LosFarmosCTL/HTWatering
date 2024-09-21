#include "valve.hpp"

bool Valve::begin()
{
  pcf8574.pinMode(VALVE_PIN, OUTPUT, LOW);

  return pcf8574.begin();
}

void Valve::open()
{
  pcf8574.digitalWrite(VALVE_PIN, HIGH);
}

void Valve::close()
{
  pcf8574.digitalWrite(VALVE_PIN, LOW);
}

bool Valve::isOpen()
{
  return pcf8574.digitalRead(VALVE_PIN) == HIGH;
}