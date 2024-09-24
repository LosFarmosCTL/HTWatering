#include "LoRaWAN.hpp"

void LoRaWAN::begin()
{
  LoRaSerial.begin(9600, SERIAL_8N1, SERIAL_RX_PIN, SERIAL_TX_PIN);
}

void LoRaWAN::sendMessage(bool confirm, unsigned char maxRetries, unsigned int length, String data)
{
  String command = "AT+DTRX=";

  command += confirm ? "1" : "0";
  command += "," + String(maxRetries);
  command += "," + String(length);
  command += "," + data;

  writeCommand(command);
}

String LoRaWAN::waitForMessage(unsigned long timeout)
{
  String response;

  auto startTime = millis();
  while (LoRaSerial.available() || (millis() - startTime) < timeout)
  {
    response += LoRaSerial.readString();
  }

  return response;
}

String LoRaWAN::waitForResponse()
{
  String response;
  while (response == "")
  {
    String received = LoRaSerial.readString();

    int index = received.indexOf("OK+RECV:02,");
    if (index != -1)
    {
      response = received.substring(index + 11);

      // remove additional lines
      int end = response.indexOf("\r\n");
      if (end != -1)
      {
        response = response.substring(0, end);
      }
    }

    if (received.indexOf("ERR") != -1)
    {
      throw "Error while receiving response";
    }
  }

  return response;
}

void LoRaWAN::configOTAA(String deviceEUI, String appEUI, String appKey, String uploadDownloadMode)
{
  writeCommand("AT+CJOINMODE=0");
  writeCommand("AT+CDEVEUI=" + deviceEUI);
  writeCommand("AT+CAPPEUI=" + appEUI);
  writeCommand("AT+CAPPKEY=" + appKey);
  writeCommand("AT+CULDLMODE=" + uploadDownloadMode);
}

void LoRaWAN::setClass(String mode)
{
  writeCommand("AT+CCLASS=" + mode);
}

void LoRaWAN::setRxWindow(String frequency)
{
  writeCommand("AT+CRXP=0,0," + frequency);
}

void LoRaWAN::setFrequencyMask(String mask)
{
  writeCommand("AT+CFREQBANDMASK=" + mask);
}

void LoRaWAN::setWorkMode(String mode)
{
  writeCommand("AT+CWORKMODE=" + mode);
}

void LoRaWAN::startJoin()
{
  writeCommand("AT+CJOIN=1,0,10,8");
}

void LoRaWAN::writeCommand(String command)
{
  LoRaSerial.print(command + "\r\n");
  delay(100);
}
