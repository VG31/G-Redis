#include <arpa/inet.h>
#include <errno.h>
#include <stdio.h>
#include <string.h>


#include "io.h"
#include "request.h"
#include "message.h"

int32_t one_request(int connfd) {

    // Firstly, read the 4 byte to get the length of the payload
    char rbuf[4 + k_max_msg + 1];       // 4[length byte] + 4096[Payload] + 1["\0"]

    errno = 0;

    int32_t err = read_full(connfd, rbuf, 4);

    if (err) {
        message(errno == 0 ? "EOF" : "read() error");
        return err;
    }

    uint32_t len = 0;

    memcpy(&len, rbuf, 4);

    if (len > k_max_msg) {
        message("Message too long");
        return -1;
    }


    err = read_full(connfd, &rbuf[4], len);     // Reading from &rbuf[4] till &rbuf[4] + len - 1

    if (err) {
        message("read() error");
        return err;
    }

    printf("Client says: %.*s\n", len, &rbuf[4]);

    const char reply[] = "Hello World!!!";
    char wbuf[4 + sizeof(reply)];       // Wbuf[length of the payload(4) + Size of the payload]

    len = (uint32_t)strlen(reply);      // Calculate the length of the reply

    memcpy(wbuf, &len, 4);              // Copying length, wbuf[0] to wbuf[3] with the length of the message
    memcpy(&wbuf[4], reply, len);       // Copying actual message, wbuf[4] till wbuf[4 + sizeof(reply)] with the reply

    return write_full(connfd, wbuf, 4 + len);       // Send the complete message to client
}