#include "main.hpp"

void setup()
{
  delay(2000);

  DebugSerial.begin(9600);
  DebugSerial.println("DebugSerial begin...");

  bool rtcSuccess = rtc.begin();
  DebugSerial.println("RTC begin... " + String(rtcSuccess ? "SUCCESS" : "ERROR"));

  bool relaySuccess = relay.begin();
  DebugSerial.println("Relay begin... " + String(relaySuccess ? "SUCCESS" : "ERROR"));

  bool adcSuccess = adc.begin();
  DebugSerial.println("ADC begin... " + String(adcSuccess ? "SUCCESS" : "ERROR"));

  loRaWAN.begin();
  DebugSerial.println("LoRaWAN begin...");

  loRaWAN.configOTAA(DEV_EUI, JOIN_EUI, APP_KEY, "2");
  loRaWAN.setClass("2");
  loRaWAN.setWorkMode("2");

  loRaWAN.setRxWindow("869525000"); // LoRaWAN868
  loRaWAN.setFrequencyMask("0001");

  loRaWAN.startJoin();

  DebugSerial.print("LoRaWAN joining...");

  bool joined = false;
  do
  {
    String response = loRaWAN.waitForMessage(1000);
    DebugSerial.print(".");

    if (response.indexOf("+CJOIN:") != -1)
    {
      DebugSerial.println(" SUCCESS!");

      joined = true;
    }
    else if (response.indexOf("ERROR") != -1)
    {
      DebugSerial.println(" ERROR:");
      DebugSerial.println(response);

      ESP.restart();
    }
  } while (!joined);

  DebugSerial.println("Setup complete, starting loop...\n\n");
}

void loop()
{
  DebugSerial.println("\n\n=========" + rtc.currentDateFormatted() + " - " + rtc.currentTimeFormatted() + "=========");

  uint8_t temperature = rtc.getTemperature();
  uint8_t moisture = ttnEncoder.encodeMoisturePercentage(adc.readMoisture());
  uint16_t flow = adc.readFlow();

  String data = ttnEncoder.encodeSensorData(temperature, moisture, flow);
  String message = ttnEncoder.encodeHexTTNMessage(data);

  DebugSerial.printf("Temperature: %dºC\n", temperature);
  DebugSerial.printf("Moisture: %d%%\n", moisture);
  DebugSerial.printf("Water Flow: %d??\n\n", flow);

  DebugSerial.println("Sending encoded message: " + message);

  loRaWAN.sendMessage(true, 15, message.length(), message);

  DebugSerial.println("\nWaiting for response...");
  String response;
  do
  {
    try
    {
      response = loRaWAN.waitForResponse();

      DownlinkMessage downlinkMessage = ttnEncoder.decodeDownlinkMessage(response);
      if (downlinkMessage.type == None)
      {
        DebugSerial.println("==> Sent message, no downlink received");
      }
      else
      {
        DebugSerial.print("Downlink message received... ");

        switch (downlinkMessage.type)
        {
        case OpenValve:
          DebugSerial.println("==> Open Valve");
          relay.openValve();
          break;
        case CloseValve:
          DebugSerial.println("==> Close Valve");
          relay.closeValve();
          break;
        case Unknown:
          DebugSerial.println("==> Unknown message");
          break;
        }
      }
    }
    catch (String e)
    {
      DebugSerial.println("==> Error while receiving response");
    }
  } while (response == "");

  delay(10000);
}