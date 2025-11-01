#include "GatewayMgr.h"

// ---------------- Constructor ----------------
GatewayMgr::GatewayMgr(RH_RF95 *loraModule)
{
    lora = loraModule;
}

void GatewayMgr::begin()
{
    pinMode(LORA_RST_PIN, OUTPUT);
    digitalWrite(LORA_RST_PIN, LOW);
    delay(10);
    digitalWrite(LORA_RST_PIN, HIGH);
    delay(10);

    if (!lora->init())
    {
        Serial.println("LoRa init failed!");
        while (1)
            ;
    }
    if (!lora->setFrequency(LORA_FREQ))
    {
        Serial.println("setFrequency failed!");
        while (1)
            ;
    }
    lora->setTxPower(10, false);
    Serial.println("LoRa init OK.");
}

bool GatewayMgr::loraTxPacket(const Packet &pkt)
{
    uint8_t buf[sizeof(Packet)];
    memcpy(buf, &pkt, sizeof(Packet));
    bool ok = lora->send(buf, sizeof(buf));
    if (ok)
        lora->waitPacketSent();
    return ok;
}

void GatewayMgr::loraRxPacket(PacketCallback callback)
{

    if (!lora->available())
        return;

    Packet data;

    memset(&data, 0, sizeof(Packet)); // เคลียร์ struct ป้องกันค่าขยะ

    if (lora->available())
    {
        uint8_t buf[sizeof(Packet)] = {0};
        uint8_t len = sizeof(buf);

        if (lora->recv(buf, &len))
        {
            if (len == sizeof(Packet))
            {
                memcpy(&data, buf, sizeof(Packet));
                data.rssi = lora->lastRssi(); // ใส่ค่า RSSI ลง Packet
            }
        }
    }

    if (callback)
        callback(data);
}
