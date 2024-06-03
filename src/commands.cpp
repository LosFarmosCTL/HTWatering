#include <commands.hpp>
#include <lora.hpp>

void configOTTA(String deviceEUI, String appEUI, String appKey, String uploadDownloadMode)
{
  writeCommand("AT+CJOINMODE=0");
  writeCommand("AT+CDEVEUI=" + deviceEUI);
  writeCommand("AT+CAPPEUI=" + appEUI);
  writeCommand("AT+CAPPKEY=" + appKey);
  writeCommand("AT+CULDLMODE=" + uploadDownloadMode);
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
