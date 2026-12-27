#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <errno.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/ip.h>


// struct sockaddr_in {
//     uint16_t sin_family;    // AF_INET
//     uint16_t sin_port;      // PORT, this is for the little endian
//     struct in_addr sin_addr;    // IPv4, this is for the big endian
// };

// struct in_addr {
//     uint32_t s_addr;    // IPv4 in big endian
// };

static void die (const char *message) {     // Used to print errors message
    int err = errno;
    fprintf(stderr, "[%d] %s\n", err, message);
    abort();    // Termination
}


int main() {
    int fd = socket(AF_INET, SOCK_STREAM, 0);

    if (fd < 0) {
        die("socket()");
    }

    struct sockaddr_in addr = {};
    addr.sin_family = AF_INET;
    addr.sin_port = ntohs(1235);
    addr.sin_addr.s_addr = ntohl(INADDR_LOOPBACK);      // INADDR_LOOPBACK: 127.0.0.1

    int rcv = connect(fd, (const struct sockaddr *) &addr, sizeof(addr));

    if (rcv) {
        die("connect()");
    }

    char msg[] = "Hello, This is the Client side";

    write(fd, msg, strlen(msg));

    char rbuf[64] = {};
    ssize_t n = read(fd, rbuf, sizeof(rbuf) - 1);

    if (n < 0) {
        die("read()");
    }

    printf("Server says: %s\n", rbuf);

    close(fd);


    return 0;
    
}