#include <arpa/inet.h>
#include <errno.h>
#include <stdio.h>
#include <string.h>


#include "io.h"
#include "query.h"
#include "message.h"


int32_t query(int fd, const char *text) {

    uint32_t len = (uint32_t)strlen(text);

    if (len > k_max_msg) {
        return -1;
    }

    // Sending request

    char wbuf[4 + k_max_msg];

    memcpy(wbuf, &len, 4);
    memcpy(&wbuf[4], text, len);

    int w_err = write_full(fd, wbuf, 4 + len);

    if (w_err) {
        return -1;
    }

    char rbuf[4 + k_max_msg + 1];

    errno = 0;

    int32_t r_err = read_full(fd, rbuf, 4);

    if (r_err) {
        message(errno == 0 ? "EOF" : "read() error");
        return r_err;
    }

    memcpy(&len, rbuf, 4);

    if (len > k_max_msg) {
        message("Too long");
        return -1;
    }

    // Reply body
    int32_t err = read_full(fd, &rbuf[4], len);

    if (err) {
        message("read() error");
        return err;
    }

    printf("Server says: %.*s\n", len, &rbuf[4]);

    return 0;

}