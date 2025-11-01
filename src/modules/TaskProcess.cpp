#include "TaskProcess.h"

TaskProcess::TaskProcess()
{
   
    r_head = r_tail = r_count = 0;
    s_head = s_tail = s_count = 0;
}
void TaskProcess:: begin(){

 pinMode(RELAY_PIN, OUTPUT);
 digitalWrite(RELAY_PIN, LOW);
}
void TaskProcess::enqueue(Packet pkt, Packet *buffer, int &head, int &tail, int &count, int max_size)
{
    if (count >= max_size)
    {
        // ลบ packet เก่าที่ head
        head = (head + 1) % max_size;
        count--;
       // Serial.println("[QUEUE] Buffer full -> dropped oldest packet.");
    }
    buffer[tail] = pkt;
    tail = (tail + 1) % max_size;
    count++;

/*     Serial.print("[QUEUE] Enqueued packet | Sender: ");
    Serial.print(pkt.sender_id);
    Serial.print(" -> Target: ");
    Serial.print(pkt.target_id);
    Serial.print(" | Type: 0x");
    Serial.print(pkt.type, HEX);
    Serial.print(" | Payload: ");
    Serial.print(pkt.payload);
    Serial.print(" | Queue size: ");
    Serial.println(count); */
}

Packet TaskProcess::dequeue(Packet *buffer, int &head, int &tail, int &count)
{
    if (count == 0)
    {
        Serial.println("[QUEUE] Attempt to dequeue but queue is empty.");
        return Packet(); // กัน empty
    }
    Packet pkt = buffer[head];
    head = (head + 1) % MAX_NODE_QUEUE;
    count--;

/*     Serial.print("[QUEUE] Dequeued packet | Sender: ");
    Serial.print(pkt.sender_id);
    Serial.print(" | Remaining queue size: ");
    Serial.println(count); */

    return pkt;
}

bool TaskProcess::isEmpty(int count)
{
    return count == 0;
}

void TaskProcess::add_pkt(const Packet &pkt)
{
    if (pkt.target_id == DEFAULT_SERVER_ID)
    {
        // Serial.println("[TASK] Packet accepted for this server.");

        enqueue(pkt, r_packets_queue, r_head, r_tail, r_count, MAX_NODE_QUEUE);
        pk_data = pkt;
        if (pkt.type == 0x01)
        {
            enqueue(pkt, status_packets, s_head, s_tail, s_count, MAX_NODE_QUEUE);
            pk_status = pkt;  // ✅ เก็บสถานะล่าสุดเอาไว้
            // Serial.println("[TASK] Added STATUS packet to s_queue.");
        }
        else if (pkt.type == 0x02)
        {
            node_id = pkt.sender_id;
            payload = pkt.payload;

            // Serial.print("[TASK] ALERT packet received | Node: ");
            // Serial.print(node_id);
            // Serial.print(" | Payload: ");
            // Serial.println(payload);

            switch (pkt.payload)
            {
            case 0:
               digitalWrite(RELAY_PIN, HIGH);
                countdown += 10UL;
                // Serial.println("[TASK] Emergency mode triggered -> relay=LOW, countdown+10s");
                break;
            case 1:
                countdown += 10UL;
                // Serial.println("[TASK] Normal mode -> countdown+10s");
                break;
            case 2:
                countdown += 10UL;
                // Serial.println("[TASK] Watch mode -> countdown+10s");
                break;
            }
        }
        else if (pkt.type == 0x04)
        {
            
             digitalWrite(RELAY_PIN, LOW);
            countdown = 0;
            // Serial.println("[TASK] Cancel countdown -> relay=HIGH");
        }
    }
}

void TaskProcess::process_r_queue(PacketCallback callback)
{
    // TODO: future use
}

void TaskProcess::show_packets()
{
    // Serial.println("=== Queue Messages ===");
    int idx = r_head;
    for (int i = 0; i < r_count; i++)
    {
        Packet pkt = r_packets_queue[idx];
 /*        Serial.printf("[MSG %d] Node: %d -> Target: %d | Payload: %d | Type: 0x%02X\n",
                      i + 1, pkt.sender_id, pkt.target_id, pkt.payload, pkt.type); */
                      idx = (idx + 1) % MAX_NODE_QUEUE;
    }
}

void TaskProcess::send_s_ping()
{
    // Serial.println("[TASK] Sending ping... (not implemented yet)");
}

void TaskProcess::countdown_nodes()
{
    if (countdown > 0)
    {
        countdown--;
        // Serial.print("[COUNTDOWN] Remaining: ");
        //  Serial.println(countdown);
    }
    else if (countdown == 0)
    {
       digitalWrite(RELAY_PIN, LOW);
        // Serial.println("[COUNTDOWN] Timeout reached -> relay=HIGH");
    }

    show_packets();
}

void TaskProcess::log_s_status()
{
    // Serial.println("[STATUS] Logging status...");
}

Packet TaskProcess::peek_latest()
{
    if (r_count == 0)
    {
        // Serial.println("[TASK] Node queue is empty!");
        return Packet(); // คืนค่า default
    }

    int index = (r_tail - 1 + MAX_NODE_QUEUE) % MAX_NODE_QUEUE; // ดัชนีล่าสุด
                                                                // Serial.println("[TASK] Peek latest packet.");
    return r_packets_queue[index];
}

Packet TaskProcess::status_latest()
{
    if (s_count == 0)
    {
        //.println("[TASK] Status queue is empty!");
        return Packet(); // คืนค่า default
    }

    int index = (s_tail - 1 + MAX_NODE_QUEUE) % MAX_NODE_QUEUE; // ดัชนีล่าสุด
    // Serial.println("[TASK] Peek latest STATUS packet.");
    return status_packets[index];
}
