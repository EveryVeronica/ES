#include "UpdateData.h"

// เริ่ม Wi-Fi และ Firebase
void UpdateData::begin()
{
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
    Serial.print("Connecting to Wi-Fi");
    while (WiFi.status() != WL_CONNECTED)
    {
        Serial.print(".");
        delay(300);
    }
    Serial.println("\n✅ WiFi connected!");

    ssl_client.setInsecure();
    ssl_client.setHandshakeTimeout(5);

    initializeApp(aClient, app, getAuth(user_auth), processData, "🔐 authTask");
    app.getApp<RealtimeDatabase>(Database);
    Database.url(DATABASE_URL);
}

// loop ปลอดภัย ส่งข้อมูลทีละค่า
void UpdateData::loop(int node_id, bool status, const Packet &pk_data)
{
    app.loop();  // ต้องเรียกทุก loop

    if (!app.ready()) return;

    unsigned long currentTime = millis();
    if (currentTime - lastSendTime < sendInterval) return;
    lastSendTime = currentTime;

    // ส่งข้อมูล node status ถ้ามี
     if (status) {
        Database.set<int>(aClient, "/current/int/id", node_id, processData, "RTDB_Send_Int");
        Database.set<bool>(aClient, "/current/bool/status", status, processData, "RTDB_Send_Bool");
    }

    // ส่งข้อมูล packet
    handlePacket(pk_data); 
}

// ฟังก์ชันแยกสำหรับจัดการ Packet
void UpdateData::handlePacket(const Packet &pk)
{
    switch(pk.type)
    {
        case 0x01:
            // ตัวอย่าง ถ้าอนาคตต้องส่งข้อมูล type 0x01
            break;

        case 0x02:
            Database.set<int>(aClient, "/current/int/id", pk.sender_id, processData, "RTDB_Send_Int");
            Database.set<int>(aClient, "/type/int/status", pk.payload, processData, "RTDB_Send_Int");
            break;

        case 0x04:
            Database.set<int>(aClient, "/current/int/id", pk.sender_id, processData, "RTDB_Send_Int");
            Database.set<int>(aClient, "/type/int/status", 4, processData, "RTDB_Send_Int");
            break;

        default:
            break;
    }
}

// Callback Firebase
void UpdateData::processData(AsyncResult &aResult)
{
    if (!aResult.isResult()) return;

    if (aResult.isEvent())
        Firebase.printf("Event task: %s, msg: %s, code: %d\n",
                        aResult.uid().c_str(),
                        aResult.eventLog().message().c_str(),
                        aResult.eventLog().code());

    if (aResult.isDebug())
        Firebase.printf("Debug task: %s, msg: %s\n",
                        aResult.uid().c_str(),
                        aResult.debug().c_str());

    if (aResult.isError())
        Firebase.printf("Error task: %s, msg: %s, code: %d\n",
                        aResult.uid().c_str(),
                        aResult.error().message().c_str(),
                        aResult.error().code());

    if (aResult.available())
        Firebase.printf("task: %s, payload: %s\n",
                        aResult.uid().c_str(),
                        aResult.c_str());
}
