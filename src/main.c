#include "../include/tun.h"
#include <pthread.h>

//reading utun function
void* utun_read_thread(void* arg) {
    int fd = *(int*)arg;

    while (1) {
        char buf[1500];
        ssize_t n = read(fd, buf, sizeof(buf));
        if (n > 0) {
            printf("%c", buf[0]);
        }
    }
}

//writing udp packets function
void* udp_write_thread(void* arg) {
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
    pthread_create(&thread1, NULL, utun_read_thread, &fd);
    pthread_create(&thread2, NULL, udp_write_thread, NULL);

    //wait for threads to finish
    pthread_join(thread1, NULL);
    pthread_join(thread2, NULL);

    
    return 0;
}
