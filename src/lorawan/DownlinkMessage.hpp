#include <Arduino.h>

enum DownlinkMessageType
{
  OpenValve,
  CloseValve,
  Unknown,
  None
};

struct DownlinkMessage
{
  DownlinkMessageType type;
  uint32_t payload;
};