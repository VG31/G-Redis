#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <errno.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/ip.h>

// ssize_t: Signed size (negative, 0, positive)
// size_t: Unsigned size (0 and positive values)


// struct sockaddr_in {
//     uint16_t sin_family;    // AF_INET
//     uint16_t sin_port;      // PORT, this is for the little endian
//     struct in_addr sin_addr;    // IPv4, this is for the big endian
// };

// struct in_addr {
//     uint32_t s_addr;    // IPv4 in big endian
// };

static void message(const char *message) {    // Used to print errors/important msg
    fprintf(stderr, "%s\n", message);
}

static void do_something(int connfd) {
    char rbuf[64] = {};
    ssize_t n = read(connfd, rbuf, sizeof(rbuf) - 1);

    if (n < 0) {
        message("read() error");
        return;
    }

    printf("Client says: %s\n", rbuf);

    char wbuf[] = "Hello, This is the Server side";
    write(connfd, wbuf, strlen(wbuf));  // Send message to client
}

static void die (const char *message) {     // Used to print errors message
    int err = errno;
    fprintf(stderr, "[%d] %s\n", err, message);
    abort();    // Termination
}


int main() {
    int fd = socket(AF_INET, SOCK_STREAM, 0);   // Creating a IPv4_socket TCP connection (socket(int domain, int type, int protocol))

    if (fd < 0) {
        die("socket()");
    }

    int val = 1;
    setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, &val, sizeof(val)); 

    // Bind
    struct sockaddr_in addr = {}; 
    addr.sin_family = AF_INET;
    addr.sin_port = htons(1235);    // port (htons: data size is 16 bit), Port is always small endian (16 bit)
    addr.sin_addr.s_addr = htonl(0);    // Wildcard IP 0.0.0.0 (htonl: data size is 32 bit), IP is always big endian (32 bit)
    int rcv = bind(fd, (const struct sockaddr *) &addr, sizeof(addr));
    
    if (rcv) {
        die("bind()");
    }


    // Listen
    rcv = listen(fd, SOMAXCONN);    //SOMAXCONN: maximum length for the queue of pending connections (backlog)

    if (rcv) {
        die("listen()");
    }

    while (true) {
        // Accept

        struct sockaddr_in client_addr = {};
        socklen_t addrlen = sizeof(client_addr);

        int connfd = accept(fd, (struct sockaddr *) &client_addr, &addrlen);

        if (connfd < 0) {
            continue;       // Error
        }

        do_something(connfd);
        close(connfd);
    }

    return 0;
}

