#ifndef APPCONFIG_H
#define APPCONFIG_H

#define MAX_NODE_QUEUE 5
#define MAX_NODES 20
// -------------------- CONFIG --------------------
#define WIFI_SSID "your_ssid"
#define WIFI_PASSWORD "your_password"

// =================== Node/Server ===================
#define DEFAULT_NETWORK_ID 0x00
#define DEFAULT_SERVER_ID 0x0A

// =================== LoRa ===================
#define LORA_CS_PIN    5       // LoRa SPI CS
#define LORA_RST_PIN   9     // LoRa Reset
#define LORA_IRQ_PIN   2       // LoRa IRQ
#define LORA_FREQ      433.0   // MHz

// =================== OLED / Display ===================
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET_PIN -1       // ถ้าไม่มี reset pin
#define OLED_SDA_PIN   21
#define OLED_SCL_PIN   22
#define OLED_RESET_PIN -1       // ถ้าไม่มี reset pin

// =================== Task Interval (ms) ===================
#define TASK_SHOW_PACKETS_INTERVAL       1000   // 1 วิ
#define TASK_SEND_PING_INTERVAL          10000  // 10 วิ
#define TASK_COUNTDOWN_NODES_INTERVAL    1000   // 1 วิ
#define TASK_LOG_SERVER_STATUS_INTERVAL  10000  // 10 วิ
#define RELAY_PIN 26

// =================== Other Config ===================
#define MAX_NODE_COUNT 50       // จำนวน Node สูงสุด
#define MAX_QUEUE_SIZE 50       // ขนาด queue สูงสุด
#define ALERT_RETRY_MAX 3       // จำนวน retry alert
#define PACKET_TIMEOUT 30000    // ms, timeout packet

#endif
