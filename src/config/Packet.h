#ifndef PACKET_H
#define PACKET_H
#include <Arduino.h>


struct Packet  {
  uint8_t network_id;
  uint8_t sender_id;
  uint8_t target_id;
  uint8_t type;
  uint8_t retry_count;
  int payload;   // 4 bytes
  int8_t rssi;   // 1 byte
} __attribute__((packed));



#endif


