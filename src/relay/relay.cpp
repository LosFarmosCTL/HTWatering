#include "relay.hpp"

bool Relay::begin()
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

void Relay::openValve()
{
  pcf8574.digitalWrite(VALVE_PIN, LOW);
}

void Relay::closeValve()
{
  pcf8574.digitalWrite(VALVE_PIN, HIGH);
}

bool Relay::isValveOpen()
{
  return pcf8574.digitalRead(VALVE_PIN) == LOW;
}