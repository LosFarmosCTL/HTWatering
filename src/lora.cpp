#include <lora.hpp>

void sendMessage(uint8_t confirm, uint8_t nbtrials, size_t length, String data)
{
  char *command;
  sprintf(command, "AT+DTRX=%d,%d,%d,%s", confirm, nbtrials, length, data);
  writeCommand(command);
}

void writeCommand(String command)
{
  LoRaSerial.print(command + "\r\n");
  delay(100);
}

String waitForMessage(unsigned long timeout)
{
  String response;

  auto startTime = millis();
  while (LoRaSerial.available() || (millis() - startTime) < timeout)
  {
    response += LoRaSerial.readString();
  }

  return response;
}

String receiveMessage()
{
  writeCommand("AT+DRX?");

  return waitForMessage(500);
}
