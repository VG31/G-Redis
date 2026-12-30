#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <unistd.h>
#include <assert.h>
#include <errno.h>
#include "io.h"

int32_t read_full(int fd, char *buf, size_t n) {
    
    while (n > 0) {
        ssize_t rcv = read(fd, buf, n);

        if (rcv <= 0) {
            return -1;      // Error
        }

        assert((size_t)rcv <= n);

        n = n - (size_t)rcv;

        buf = buf + rcv;
    }

    return 0;
}


int32_t write_full(int fd, const char *buf, size_t n) {

    while (n > 0) {
        ssize_t rcv = write(fd, buf, n);

        if (rcv < 0 && errno == EINTR) {
            continue;
        }

        if (rcv <= 0) {
            return -1;
        }

        assert((size_t)rcv <= n);

        n = n - (size_t)rcv;

        buf = buf + (size_t)rcv;  
    }

    return 0;
}