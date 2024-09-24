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

byte TTNEncoder::decodeHexByte(String hexByte)
{
  return strtol(hexByte.c_str(), NULL, 16);
}

void TTNEncoder::decodeHexTTNResponse(String response, byte *message)
{
  for (int i = 0; i < response.length(); i += 2)
  {
    message[i / 2] = decodeHexByte(response.substring(i, i + 2));
  }
}

uint8_t TTNEncoder::encodeMoisturePercentage(uint16_t moisture)
{
  return map(moisture, MOISTURE_AIR, MOISTURE_WATER, 0, 100);
}
