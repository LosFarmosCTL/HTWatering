/*******************************************************************************
 * Copyright (c) 2024  Rolf Brunk & Holger Martin für Digitz, TTN und OSM
 * gestestet mit TTGO LoRa32-OLED + E78 868LN22S LoRa Modul
 *******************************************************************************
 */

#include <Arduino.h>

#include "credentials.hpp"

#define SERIAL_RX_PIN 16
#define SERIAL_TX_PIN 17

void sendMessage(uint8_t confirm, uint8_t nbtrials, size_t length, String data);
void writeCommand(String command);

void startJoin();
void configOTTA(String deviceEUI, String appEUI, String appKey, String uploadDownloadMode);
void setClass(String mode);
void setRxWindow(String frequency);
void setFrequencyMask(String mask);

String receiveMessage();
String waitForMessage(unsigned long time);

auto LoRaSerial = Serial2;
auto DebugSerial = Serial;

String encodeHexTTNMessage(String message)
{
  String hexValue = "";
  char buffer[3];

  for (auto &&character : message)
  {
    snprintf(buffer, sizeof(buffer), "%02X", static_cast<unsigned int>(static_cast<uint8_t>(character)));
    hexValue += String(buffer);
  }

  return hexValue;
}

void setup()
{
  delay(2000);

  DebugSerial.begin(9600);
  DebugSerial.println("DebugSerial start...");

  LoRaSerial.begin(9600, SERIAL_8N1, SERIAL_RX_PIN, SERIAL_TX_PIN);
  DebugSerial.println("LoRaSerial start...");

  writeCommand("AT+ILOGLVL=5");
  writeCommand("AT+CSAVE");
  writeCommand("AT+IREBOOT=0");

  delay(5000);

  configOTTA(DEV_EUI, JOIN_EUI, APP_KEY, "2");

  auto response = waitForMessage(1000);
  DebugSerial.println(response);

  setClass("2");
  writeCommand("AT+CWORKMODE=2");
  setRxWindow("869525000"); // LoRaWAN868
  setFrequencyMask("0001");

  response = waitForMessage(1000);
  DebugSerial.println(response);

  startJoin();
  DebugSerial.print("Joining");

  while (1)
  {
    response = waitForMessage(1000);
    DebugSerial.print(".");

    if (response.indexOf("+CJOIN:") != -1)
    {
      DebugSerial.println(" Join SUCCESSFUL.\n");

      break;
    }
    else if (response.indexOf("ERROR") != -1)
    {
      DebugSerial.println(" Join ERROR.\n");

      ESP.restart();
    }
  }

  DebugSerial.println("Setup complete, starting loop...");

  delay(1000);
}

void loop()
{
  uint16_t temperature = 21; // ºC
  uint8_t humidity = 45;     // %
  uint16_t pressure = 1022;  // hPa

  auto message = String();
  message += highByte(temperature);
  message += lowByte(temperature);
  message += highByte(pressure);
  message += lowByte(pressure);
  message += humidity;
  auto encodedMessage = encodeHexTTNMessage(message);

  DebugSerial.println("---------- SENDING ----------");

  DebugSerial.printf("Temperature: %dºC\n", temperature);
  DebugSerial.printf("Humidity: %d%%\n", humidity);
  DebugSerial.printf("Pressure: %dhPa\n\n", pressure);

  DebugSerial.println("Encoded message: " + encodedMessage);
  DebugSerial.println("-----------------------------\n\n");

  sendMessage(1, 15, message.length(), encodedMessage);

  String response;
  while (true)
  {
    response = receiveMessage();

    DebugSerial.println("--------- RECEIVING ---------");
    DebugSerial.println(response + "\n");

    if (response.indexOf("OK") != -1)
    {
      DebugSerial.println("==> Response OK\n");
      break;
    }
    else if (response.indexOf("ERR") != -1)
    {
      DebugSerial.println("==> Response Error\n");
      break;
    }
  }

  auto i = -1;
  if ((i = response.indexOf("rssi =")) != -1)
  {
    String rssi = response.substring(i + 7, i + 22);
    DebugSerial.printf("\nReceived LinkCheck, RSSI = %s\n", rssi);
  }

  if ((i = response.indexOf("index")) != -1)
  {
    String index = response.substring(i + 5, i + 9);
    DebugSerial.printf("Index: %s\n", i);
  }

  DebugSerial.println("-----------------------------\n\n");

  delay(30000);
}

void writeCommand(String command)
{
  LoRaSerial.print(command + "\r\n");
  delay(100);
}

void configOTTA(String deviceEUI, String appEUI, String appKey, String uploadDownloadMode)
{
  writeCommand("AT+CJOINMODE=0");
  writeCommand("AT+CDEVEUI=" + deviceEUI);
  writeCommand("AT+CAPPEUI=" + appEUI);
  writeCommand("AT+CAPPKEY=" + appKey);
  writeCommand("AT+CULDLMODE=" + uploadDownloadMode);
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

void sendMessage(uint8_t confirm, uint8_t nbtrials, size_t length, String data)
{
  char *command;
  sprintf(command, "AT+DTRX=%d,%d,%d,%s", confirm, nbtrials, length, data);
  writeCommand(command);
}

String receiveMessage()
{
  writeCommand("AT+DRX?");

  return waitForMessage(500);
}

void setClass(String mode)
{
  writeCommand("AT+CCLASS=" + mode);
}

void setRxWindow(String frequency)
{
  writeCommand("AT+CRXP=0,0," + frequency);
}

void setFrequencyMask(String mask)
{
  writeCommand("AT+CFREQBANDMASK=" + mask);
}

void startJoin()
{
  writeCommand("AT+CJOIN=1,0,10,8");
}
