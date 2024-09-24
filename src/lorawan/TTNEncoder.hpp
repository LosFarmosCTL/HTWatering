#include <Arduino.h>

#define MOISTURE_AIR 20000
#define MOISTURE_WATER 0

class TTNEncoder
{
public:
  String encodeSensorData(uint8_t temperature, uint8_t humidity, uint16_t flow);

  String encodeHexTTNMessage(String message);
  void decodeHexTTNResponse(String response, byte *message);

  byte decodeHexByte(String hexByte);
  uint8_t encodeMoisturePercentage(uint16_t moisture);
};