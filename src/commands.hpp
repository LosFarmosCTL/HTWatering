#include <Arduino.h>

void startJoin();
void configOTTA(String deviceEUI, String appEUI, String appKey, String uploadDownloadMode);
void setClass(String mode);
void setRxWindow(String frequency);
void setFrequencyMask(String mask);
