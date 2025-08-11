#ifndef PACKET_QUEUE_H
#define PACKET_QUEUE_H

#include <stddef.h>

#define MAX_QUEUE_SIZE 1024
#define MAX_PACKET_SIZE 1500

typedef struct {
    unsigned char data[MAX_PACKET_SIZE];
    size_t len;
} Packet;

typedef struct {
    Packet packets[MAX_QUEUE_SIZE];
    int head;
    int tail;
    int count;
} PacketQueue;

void init_queue(PacketQueue *q);
int is_queue_empty(PacketQueue *q);
int is_queue_full(PacketQueue *q);
int enqueue(PacketQueue *q, const Packet *pkt);
int dequeue(PacketQueue *q, Packet *pkt);

#endif
