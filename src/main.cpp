/*******************************************************************************
 * Copyright (c) 2024  Rolf Brunk & Holger Martin für Digitz, TTN und OSM
 * gestestet mit TTGO LoRa32-OLED + E78 868LN22S LoRa Modul
 *******************************************************************************
 */

#include <Arduino.h>

#include "credentials.hpp"

#define SERIAL_RX_PIN 16
#define SERIAL_TX_PIN 17

String waitMsg(unsigned long time);
void sendMsg(uint8_t confirm, uint8_t nbtrials, size_t length, String data);
String receiveMsg();
void writeCMD(String command);
void configOTTA(String device_eui, String app_eui, String app_key, String ul_dl_mode);
void startJoin();
void setFreqMask(String mask);
void setRxWindow(String freq);
void setClass(String mode);

// Dummy Werte

float tmp = 21;
float hum = 45;
float pressure = 1022; // hPa

String response;
String message;

typedef enum
{
  kError = 0,
  kConnecting,
  kConnected,
  kSending
}

State_t;

State_t State = kConnecting;

//-------------------------------------------------------------------------------
// Diese Funktion konvertiert einen String in ein AT-Befehl kompatibles HEX-Format
//--------------------------------------------------------------------------------
String cvToHexString(String myText)
{
  String hexText = "";
  char buff[2];
  for (int i = 0; i < myText.length(); i++)
  {
    char myChar = myText.charAt(i);
    sprintf(buff, "%02X", myChar);
    hexText += (String)buff;
  }
  return hexText;
}

void setup()
{
  delay(3000);

  Serial.begin(9600);
  Serial.println("Serial start...");
  delay(1000);

  Serial2.begin(9600, SERIAL_8N1, SERIAL_RX_PIN, SERIAL_TX_PIN);
  Serial.println("Serial2 start...");
  delay(1000);

  writeCMD("AT+ILOGLVL=5\r\n");
  writeCMD("AT+CSAVE\r\n");
  writeCMD("AT+IREBOOT=0\r\n");

  delay(5000);

  configOTTA(DEV_EUI, JOIN_EUI, APP_KEY, "2"); // Upload/Download-Mode

  response = waitMsg(1000);
  Serial.println(response);

  setClass("2"); // Set Class Mode
  writeCMD("AT+CWORKMODE=2\r\n");
  setRxWindow("869525000"); // LoRaWAN868

  // LoRaWAN868 TX Freq
  // 868.1 - SF7BW125 to SF12BW125
  // 868.3 - SF7BW125 to SF12BW125 and SF7BW250
  // 868.5 - SF7BW125 to SF12BW125
  // 867.1 - SF7BW125 to SF12BW125
  // 867.3 - SF7BW125 to SF12BW125
  // 867.5 - SF7BW125 to SF12BW125
  // 867.7 - SF7BW125 to SF12BW125
  // 867.9 - SF7BW125 to SF12BW125
  // 868.8 - FSK

  setFreqMask("0001");
  delay(100);
  response = waitMsg(1000);
  Serial.println(response);

  startJoin();
  Serial.print("\nStart Join");

  while (1)
  {
    response = waitMsg(1000);
    Serial.print(".");

    // Serial.println(response);
    if (response.indexOf("+CJOIN:") != -1)
    {
      State = kConnected;
      Serial.print("Join SUCCESSFUL.\n");

      break;
    }
    else if (response.indexOf("ERROR") != -1)
    {
      State = kError;
      Serial.print("Join ERROR.\n");

      ESP.restart();
    }
  }
  delay(2000);
}

void loop()
{
  delay(30000);
  int16_t index1;

  uint16_t tmp16 = (uint16_t)tmp;
  uint16_t hum16 = (uint16_t)hum;
  uint8_t hum8 = (uint8_t)hum16;
  uint16_t pressure16 = (uint16_t)pressure;
  Serial.print("\nTemperatur=");
  Serial.print(tmp16);
  Serial.println("°C");
  Serial.print("Luftfeuchtigkeit=");
  Serial.print(hum16);
  Serial.println("%rel");
  Serial.print("Luftdruck=");
  Serial.print(pressure16);
  Serial.println("hPa");

  message = "     ";
  message[0] = highByte(tmp16);
  message[1] = lowByte(tmp16);
  message[2] = highByte(pressure16);
  message[3] = lowByte(pressure16);
  message[4] = hum8;

  Serial.println(lowByte(tmp16));
  Serial.println("Message:" + cvToHexString(message));

  sendMsg(1, 15, message.length(), cvToHexString(message));

  while (1)
  {
    State = kSending;
    response = receiveMsg();
    Serial.println("\n\n++++++++++++++");
    Serial.println(response);
    Serial.println("------------------");
    if (response.indexOf("OK") != -1)
    {
      //          Serial.println("Response OK");
      break;
    }
    else if (response.indexOf("ERR") != -1)
    {
      State = kError;
      Serial.println("Response Error");
      break;
    }
  }
  if ((index1 = response.indexOf("rssi =")) != -1)
  {
    Serial.println("\nLinkCheck empfangen");
    Serial.println("RSSI=");
    Serial.println(response.substring(index1 + 7, index1 + 22).c_str());
    Serial.println("     ");
  }
  else
  {
    Serial.println("------------------      ");
  }

  if ((index1 = response.indexOf("index")) != -1)
  {
    Serial.println("                          ");

    Serial.println("Index=");
    Serial.println(response.substring(index1 + 5, index1 + 9).c_str());
  }
  else
  {
    Serial.println("******************      ");
  }
}

void writeCMD(String command)
{
  Serial2.print(command);
  delay(100);
}

void configOTTA(String device_eui, String app_eui, String app_key, String ul_dl_mode)
{
  writeCMD("AT+CJOINMODE=0\r\n");
  writeCMD("AT+CDEVEUI=" + device_eui + "\r\n");
  writeCMD("AT+CAPPEUI=" + app_eui + "\r\n");
  writeCMD("AT+CAPPKEY=" + app_key + "\r\n");
  writeCMD("AT+CULDLMODE=" + ul_dl_mode + "\r\n");
}

String waitMsg(unsigned long time)
{
  String restr;
  unsigned long start = millis();
  while (1)
  {
    if (Serial2.available() || (millis() - start) < time)
    {
      String str = Serial2.readString();
      restr += str;
    }
    else
    {
      break;
    }
  }
  return restr;
}

void sendMsg(uint8_t confirm, uint8_t nbtrials, size_t length, String data)
{
  String cmd = "AT+DTRX=" + String(confirm) + ',' + String(nbtrials) + ',' + String(length) + ',' + data + "\r\n";
  writeCMD(cmd);
}

String receiveMsg()
{
  writeCMD("AT+DRX?\r\n");
  String data = waitMsg(500);
  return data;
}

void setClass(String mode)
{
  writeCMD("AT+CCLASS=" + mode + "\r\n");
}

void setRxWindow(String freq)
{
  writeCMD("AT+CRXP=0,0," + freq + "\r\n");
}

void setFreqMask(String mask)
{
  writeCMD("AT+CFREQBANDMASK=" + mask + "\r\n");
}

void startJoin()
{
  writeCMD("AT+CJOIN=1,0,10,8\r\n");
}
