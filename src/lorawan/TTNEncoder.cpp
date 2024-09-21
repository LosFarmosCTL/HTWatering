#include "TTNEncoder.hpp"

String TTNEncoder::encodeSensorData(uint8_t temperature, uint8_t moisturePercentage, uint16_t flow)
{
  String message;
  message += (char)temperature;
  message += (char)moisturePercentage;
  message += (char)highByte(flow);
  message += (char)lowByte(flow);

  return message;
}

String TTNEncoder::encodeHexTTNMessage(String message)
{
  String hexString = "";

  char buffer[3];
  for (auto &&character : message)
  {
    snprintf(buffer, sizeof(buffer), "%02X", static_cast<unsigned int>(static_cast<uint8_t>(character)));
    hexString += String(buffer);
  }

  return hexString;
}

uint8_t TTNEncoder::encodeMoisturePercentage(uint16_t moisture)
{
  return map(moisture, MOISTURE_AIR, MOISTURE_WATER, 0, 100);
}
