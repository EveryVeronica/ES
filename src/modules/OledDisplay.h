// ===================== ui/UIManager.h =====================
#ifndef OLEDDISPLAY_H
#define OLEDDISPLAY_H
#include <SPI.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>
#include <deque>

#include "config/AppConfig.h"
#include "config/Packet.h"

#define TIMEOUT_MS 60000 // 60 วิ



// ประกาศ extern เอาไว้ให้ไฟล์อื่นเรียกใช้
extern Adafruit_SH1106G display;

class OledDisplay
{
public:
    void begin();
    void showNodesTable();
    void alert(unsigned long countdown);
    void updateNode(Packet pkt);
    bool blinkState = false;

    unsigned long lastBlink = 0;
    unsigned long lastUpdate[MAX_NODES];
    const uint8_t ROWS_PER_PAGE = 4;
    uint8_t nodeCount = 0;
    uint8_t page = 0;
    uint8_t node_id;
    uint8_t payload;
    uint8_t run;
    bool NN = false;


    uint8_t node_id_current = 0;
    bool status_current = false;



    // กำหนดตัวจริงให้ nodeData (ครั้งเดียวในทั้งโปรเจค)
    Packet nodeData[MAX_NODES];

private:
};

#endif // UI_MANAGER_H
