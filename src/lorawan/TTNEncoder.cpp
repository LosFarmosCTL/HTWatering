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

DownlinkMessage TTNEncoder::decodeDownlinkMessage(String response)
{
  bool downlinkReceived = decodeHexByte(response.substring(0, 2)) != 0;
  if (downlinkReceived)
  {

    long length = decodeHexByte(response.substring(3, 5));
    String data = response.substring(6, 6 + length * 2);

    if (length < 2 || data.length() != length * 2 || data.length() != strspn(data.c_str(), "0123456789abcdefABCDEF"))
    {
      return DownlinkMessage{Unknown, 0};
    }

    byte message[length];
    decodeHexTTNResponse(data, message);

    switch (message[0])
    {
    case 0:
      return message[1] == 0 ? DownlinkMessage{OpenValve, 0} : DownlinkMessage{CloseValve, 0};
    // could be used for other types of downlink messages, like setting a schedule
    // case 1:
    //   return DownlinkMessage{SetSchedule, message[1]};
    default:
      return DownlinkMessage{Unknown, 0};
    }
  }
  else
  {
    return DownlinkMessage{None, 0};
  }
}

uint8_t TTNEncoder::encodeMoisturePercentage(uint16_t moisture)
{
  return map(moisture, MOISTURE_AIR, MOISTURE_WATER, 0, 100);
}
