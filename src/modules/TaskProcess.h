#ifndef TASKPROCESS_H
#define TASKPROCESS_H

#include "config/Packet.h"
#include "config/AppConfig.h"

#include <Arduino.h>

typedef void (*PacketCallback)(const Packet &pkt);

class TaskProcess
{
public:
    TaskProcess();

    void begin();
    void add_pkt(const Packet &pkt);
    void process_r_queue(PacketCallback callback);
    void show_packets();
    void send_s_ping();
    void countdown_nodes();
    void log_s_status();
    unsigned long countdown = 0; // ตัวนับถอยหลัง
    Packet peek_latest();
    Packet status_latest();
    uint8_t node_id;
    uint8_t payload;

    Packet r_packets_queue[MAX_NODE_QUEUE];
    int r_head, r_tail, r_count;

    Packet status_packets[MAX_NODE_QUEUE];
    int s_head, s_tail, s_count;
    Packet pk_status;

    Packet pk_data;


private:
    void enqueue(Packet pkt, Packet *buffer, int &head, int &tail, int &count, int max_size);
    Packet dequeue(Packet *buffer, int &head, int &tail, int &count);
    bool isEmpty(int count);
    int count(int count_var) { return count_var; }
};

#endif
