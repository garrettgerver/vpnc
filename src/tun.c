#include "../include/tun.h"

// initialize utun service, or vpn interface
int open_utun() {
    struct sockaddr_ctl addr;
    struct ctl_info info;
    
    // creates socket to communicate with MacOS kernel
    int fd = socket(PF_SYSTEM, SOCK_DGRAM, SYSPROTO_CONTROL); 
    if (fd < 0) {
        perror("socket()");
        return -1;
    }

    // gets the id for the utun control interface
    memset(&info, 0, sizeof(info));
    strncpy(info.ctl_name, UTUN_CONTROL_NAME, sizeof(info.ctl_name));
    if (ioctl(fd, CTLIOCGINFO, &info) == -1) {
        perror("ioctl(CTLIOCGINFO)");
        close(fd);
        return -1;
    }

    // connects to utunX
    memset(&addr, 0, sizeof(addr));
    addr.sc_id = info.ctl_id;
    addr.sc_len = sizeof(addr);
    addr.sc_family = AF_SYSTEM;
    addr.ss_sysaddr = AF_SYS_CONTROL;
    addr.sc_unit = 0; // next available interface

    if (connect(fd, (struct sockaddr*)&addr, sizeof(addr)) == -1) {
        perror("connect()");
        close(fd);
        return -1;
    }

    return fd;
}
