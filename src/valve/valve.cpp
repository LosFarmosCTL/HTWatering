#include "valve.hpp"

bool Valve::begin()
{
  pcf8574.pinMode(P0, OUTPUT, HIGH);
  pcf8574.pinMode(P1, OUTPUT, HIGH);
  pcf8574.pinMode(P2, OUTPUT, HIGH);
  pcf8574.pinMode(P3, OUTPUT, HIGH);
  pcf8574.pinMode(P4, OUTPUT, HIGH);
  pcf8574.pinMode(P5, OUTPUT, HIGH);
  pcf8574.pinMode(P6, OUTPUT, HIGH);
  pcf8574.pinMode(P7, OUTPUT, HIGH);

  return pcf8574.begin();
}

void Valve::open()
{
  pcf8574.digitalWrite(VALVE_PIN, LOW);
}

void Valve::close()
{
  pcf8574.digitalWrite(VALVE_PIN, HIGH);
}

bool Valve::isOpen()
{
  return pcf8574.digitalRead(VALVE_PIN) == LOW;
}