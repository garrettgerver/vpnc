#include "../include/queue_packet.h"

void queue_init(PacketQueue *q) {
    q->head = 0;
    q->tail = -1;
    q->count = 0;
}

int is_queue_empty(PacketQueue *q) {
    return q->count == 0;
}

int is_queue_full(PacketQueue *q) {
    return q->count == MAX_QUEUE_SIZE;
}

int enqueue(PacketQueue *q, const Packet *pkt) {
    if (is_queue_full(q)) return -1;
    q->tail = (q->tail + 1) % MAX_QUEUE_SIZE;
    q->packets[q->tail] = *pkt;
    q->count++;
    return 0;
}

int dequeue(PacketQueue *q, Packet *pkt) {
    if (is_queue_empty(q)) return -1;
    *pkt = q->packets[q->head];
    q->head = (q->head + 1) % MAX_QUEUE_SIZE;
    q->count--;
    return 0;
}
