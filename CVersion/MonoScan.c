#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>

/**
 * Prints usage information and exits the program.
*/
static void usage(const char *prog) {
    fprintf(stderr, "Usage: %s <IP_ADDRESS> <PORT>\nExample: %s 127.0.0.1 80\n", prog, prog);
    exit(EXIT_FAILURE);
}

/**
 * MonoScan: A simple TCP port scanner for a single IP and port.
 * Usage: MonoScan <IP_ADDRESS> <PORT>
 * Example: ./MonoScan 127.0.0.1 80
*/
int main(int argc, char *argv[]) {
    if (argc != 3){
        usage(argv[0]);
    }

    const char *ip = argv[1];
    char *end = NULL;
    long port_l = strtol(argv[2], &end, 10);
    if (!end || *end != '\0' || port_l < 1 || port_l > 65535) {
        fprintf(stderr, "Invalid port: %s\n", argv[2]);
        return 1;
}
    uint16_t port = (uint16_t)port_l;

    int s = socket(AF_INET, SOCK_STREAM, 0);
    if (s < 0) {
        perror("socket");
        return 1;
    }
    
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    if (inet_pton(AF_INET, ip, &addr.sin_addr) != 1){
        fprintf(stderr, "Invalid IP address: %s\n", ip);
        close(s);
        return 1;
    }

    int res = connect(s, (struct sockaddr *)&addr, sizeof(addr));
    if (res == 0) {
        printf("%s:%u -> OPEN\n", ip, port);
    } else {
        printf("%s:%u -> CLOSED/ERROR (errno=%d: %s)\n", ip, port, errno, strerror(errno));
    }
    close(s);
    return 0;

}