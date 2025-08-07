#include <errno.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <sys/kern_control.h>
#include <sys/sys_domain.h>
#include <sys/socket.h>

// initialize utun service, or vpn interface
int open_utun() {
    struct sockaddr_ctl addr;
    
    // creates socket to communicate with MacOS kernel
    int fd = socket(PF_SYSTEM, SOCK_DGRAM, SYSPROTO_CONTROL); 
    if (fd < 0) {
        printf("error with socket() %s", strerror(errno));
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
