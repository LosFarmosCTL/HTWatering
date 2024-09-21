#include "main.hpp"

void setup()
{
  delay(2000);

  DebugSerial.begin(9600);
  DebugSerial.println("DebugSerial begin...");

  bool rtcSuccess = rtc.begin();
  DebugSerial.println("RTC begin... " + String(rtcSuccess ? "SUCCESS" : "ERROR"));

  bool valveSuccess = valve.begin();
  DebugSerial.println("Valve begin... " + String(valveSuccess ? "SUCCESS" : "ERROR"));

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
  DebugSerial.println("=========" + rtc.currentDateFormatted() + " - " + rtc.currentTimeFormatted() + "=========");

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
    response = loRaWAN.waitForMessage(1000);

    DebugSerial.println(response);

    // FIXME: listen for the actual responses we are waiting for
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
  } while (response == "");

  delay(10000);
}