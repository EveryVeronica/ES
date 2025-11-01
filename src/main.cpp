#include <QueueArray.h> // ใช้ Queue library
#include <WiFi.h>       // สำหรับเช็ค network
#include <Ticker.h>     // สำหรับ non-blocking periodic tasks

#include "modules/GatewayMgr.h"
#include "modules/TaskProcess.h"
#include "modules/OledDisplay.h"
#include "modules/UpdateData.h"


#include "config/AppConfig.h" // include config
#include "config/Packet.h"

int cont = 0;

bool isRunning = false;           // สถานะการทำงาน
unsigned long lastPacketTime = 0; // สำหรับตรวจจับ timeout
static unsigned long lastPageChange = 0;
static unsigned long lastPing[21] = {0}; // lastPing[1] ถึง lastPing[20]

uint8_t NODE_IDS[MAX_NODES] = {0x01, 0x02, 0x03, 0x04, 0x05,
                               0x06, 0x07, 0x08, 0x09, 0x0A,
                               0x0B, 0x0C, 0x0D, 0x0E, 0x0F,
                               0x10, 0x11, 0x12, 0x13, 0x14};
Packet Pk;

// -------------------- TIMERS --------------------
Ticker ticker_show_packets;
Ticker ticker_send_ping;
Ticker ticker_countdown;


// Ticker ticker_log_status;

// -------------------- FUNCTION DECLARATIONS --------------------
// สร้าง LoRa object
RH_RF95 lora(LORA_CS_PIN, LORA_IRQ_PIN); // ตัวอย่าง: CS=5, INT=2
// สร้าง GatewayMgr และส่ง pointer ของ lora
GatewayMgr network(&lora); // ส่ง &lora เป็น pointer

TaskProcess task; // สร้าง TaskProcess object
OledDisplay oled; // สร้าง OledDisplay object

UpdateData update_data; // สร้าง UpdateData

// wrapper functions
void show_packets_cb()
{
  oled.showNodesTable();
  oled.alert(task.countdown);
}

void send_s_ping_cb()
{
  static unsigned long pingStartTime = 0;

  // ถ้าไม่ได้รอ Node → ส่ง ping ใหม่
  if (!isRunning)
  {

    isRunning = true;
    pingStartTime = millis();

    Pk.network_id = DEFAULT_NETWORK_ID;
    Pk.sender_id = DEFAULT_SERVER_ID;
    Pk.target_id = NODE_IDS[cont];
    Pk.payload = 2;
    Pk.type = 0x04;

    oled.NN = false;
    network.loraTxPacket(Pk);
    oled.run = NODE_IDS[cont];
    cont++;

    // Serial.printf("ส่ง ping ไปที่ Node %d\n", NODE_IDS[i]);
  }
  else
  {

    Packet latest = task.status_latest();

    if (latest.type == 0x01)
    {
      oled.updateNode(latest);
      oled.NN = true;
      isRunning = false;
    }
    else
    {
      isRunning = false;
    }
  }

  if (cont >= MAX_NODES)
    cont = 0;
}

void countdown_nodes_cb() { task.countdown_nodes(); }
void log_s_status_cb() { task.log_s_status(); }



void setup()
{
  Serial.begin(115200);
  Serial.println("Start System");

  // -------------------- INIT --------------------
  network.begin(); // เริ่ม LoRa
  oled.begin();    // เริ่ม OLED
  update_data.begin();
  task.begin();
  // -------------------- INIT NON-BLOCKING TASKS --------------------
  // ใช้ wrapper function
  ticker_show_packets.attach(0.5, show_packets_cb);
  ticker_send_ping.attach(3, send_s_ping_cb);
  ticker_countdown.attach(1, countdown_nodes_cb);
}



void loop()
{


  // -------------------- RECEIVE DATA FROM LORA --------------------
  network.loraRxPacket([](const Packet &pkt)
                       {
                         lastPacketTime = millis(); // ได้ packet แล้ว
                         task.add_pkt(pkt);         // ส่ง packet ไปยัง TaskManager
                       });

  // -------------------- PROCESS QUEUE --------------------
  task.process_r_queue([](const Packet &pkt) {});

  oled.node_id = task.node_id;
  oled.payload = task.payload;


  
  
  update_data.loop(oled.node_id_current, oled.status_current,task.pk_data);

  // ถ้า 5 นาทีไม่ได้ packet → re-init LoRa
  if (millis() - lastPacketTime > 300000UL)
  {

    Serial.println("=== LoRa timeout, reinitializing..");
    network.begin();
    lastPacketTime = millis();
  }

  // เปลี่ยนหน้าอัตโนมัติทุก 10 วินาที

  if (millis() - lastPageChange > 10000)
  {
    lastPageChange = millis();

    uint8_t totalPages = (oled.nodeCount + oled.ROWS_PER_PAGE - 1) / oled.ROWS_PER_PAGE;
    if (totalPages == 0)
      totalPages = 1;

    oled.page++;
    if (oled.page >= totalPages)
      oled.page = 0;
  }

  delay(10);
}
