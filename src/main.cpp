/*******************************************************************************
 * Copyright (c) 2024  Rolf Brunk & Holger Martin für Digitz, TTN und OSM
 * gestestet mit TTGO LoRa32-OLED + E78 868LN22S LoRa Modul
 *******************************************************************************
 */

#include <main.hpp>
#include <commands.hpp>
#include <lora.hpp>

#define DebugSerial Serial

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
