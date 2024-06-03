#include <Arduino.h>

#define LoRaSerial Serial2

void sendMessage(uint8_t confirm, uint8_t nbtrials, size_t length, String data);
void writeCommand(String command);

String receiveMessage();
String waitForMessage(unsigned long time);
