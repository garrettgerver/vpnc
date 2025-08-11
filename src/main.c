#include "../include/tun.h"
#include "../include/queue_packet.h"
#include <pthread.h>

// initialize packet queue
PacketQueue queue;
pthread_mutex_t queue_mutex = PTHREAD_MUTEX_INITIALIZER;

// reading utun function
void* read_thread(void* arg) {
    int fd = *(int*)arg;
    Packet pkt;

    while (1) {
        ssize_t n = read(fd, pkt.data, sizeof(pkt.data));
        if (n > 0) {
            pkt.len = n;
            pthread_mutex_lock(&queue_mutex);
            enqueue(&queue, &pkt);
            pthread_mutex_unlock(&queue_mutex);
        }
    }
    return NULL;
}

// writing udp packets function. to demo, it just prints to cli
void* write_thread(void* arg) {
    Packet pkt;

    while (1) {
        pthread_mutex_lock(&queue_mutex);
        if (!is_queue_empty(&queue)) {
            dequeue(&queue, &pkt);
            pthread_mutex_unlock(&queue_mutex);
            printf("Packet length: %zu\n", pkt.len); // demo print
        } else {
            pthread_mutex_unlock(&queue_mutex);
        }
    }
    return NULL;
}

int main(int argc, char** argv) {
    int fd = open_utun();
    if (fd == -1) {
	    fprintf(stderr, "Unable to establish UTUN descriptor - aborting\n");
		exit(1);
    }

    // create threads for multithreading read/write
    pthread_t thread1, thread2;
    pthread_create(&thread1, NULL, read_thread, &fd);
    pthread_create(&thread2, NULL, write_thread, NULL);

    // wait for threads to finish
    pthread_join(thread1, NULL);
    pthread_join(thread2, NULL);
    
    return 0;
}
