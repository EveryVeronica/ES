#ifndef GATEWAYMGR_H
#define GATEWAYMGR_H
#include "config/AppConfig.h"
#include "config/Packet.h"
#include <Arduino.h>
#include <RH_RF95.h> // LoRa library
typedef void (*PacketCallback)(const Packet &pkt);

class GatewayMgr
{
private:
    RH_RF95 *lora; // ตัวจัดการ LoRa
public:
    GatewayMgr(RH_RF95 *loraModule);
    void begin();
    // ---------- LoRa Communication ----------
    void loraRxPacket(PacketCallback callback); // รับ packet จาก Node
    bool loraTxPacket(const Packet &pkt);       // ส่ง packet ไป Node
};

#endif
