#include <Arduino.h>

#define LoRaSerial Serial2

#define SERIAL_RX_PIN 16
#define SERIAL_TX_PIN 17

class LoRaWAN
{
public:
  void begin();

  void sendMessage(bool confirm, unsigned char maxRetries, unsigned int length, String data);
  String waitForMessage(unsigned long time);
  String waitForResponse();

  void configOTAA(String deviceEUI, String appEUI, String appKey, String uploadDownloadMode);

  void setClass(String mode);
  void setRxWindow(String frequency);
  void setFrequencyMask(String mask);
  void setWorkMode(String mode);

  void startJoin();

private:
  void writeCommand(String command);
};
