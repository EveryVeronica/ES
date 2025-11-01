#ifndef UPDATEDATA_H
#define UPDATEDATA_H

#define ENABLE_USER_AUTH
#define ENABLE_DATABASE

#include <Arduino.h>
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <FirebaseClient.h>

// 🔧 Network and Firebase credentials
#define WIFI_SSID "CCTV"
#define WIFI_PASSWORD "11111111"

#define Web_API_KEY "AIzaSyAghrJeehIFZk5muYAGtV6Wx-z3pZLTNIg"
#define DATABASE_URL "https://react-app-814e7-default-rtdb.asia-southeast1.firebasedatabase.app/"
#define USER_EMAIL "veronica.in.th@gmail.com"
#define USER_PASS "11111111"
#include "config/Packet.h"
class UpdateData
{
public:
    void begin();
    void loop(int node_id,bool status,const Packet &pk_data);
    void handlePacket(const Packet &pk);
    static void processData(AsyncResult &aResult);

private:
    // Firebase Components
    UserAuth user_auth = UserAuth(Web_API_KEY, USER_EMAIL, USER_PASS);
    FirebaseApp app;
    WiFiClientSecure ssl_client;
    using AsyncClient = AsyncClientClass;
    AsyncClient aClient{ssl_client};
    RealtimeDatabase Database;

    // Timer variables
    unsigned long lastSendTime = 0;
    const unsigned long sendInterval = 10000; // 10 seconds

    // Data to send
    int intValue = 0;
    float floatValue = 0.01;
    String stringValue = "";
};

#endif
