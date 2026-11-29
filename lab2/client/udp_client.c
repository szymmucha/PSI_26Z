#include <arpa/inet.h>
#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <time.h>
#include <sys/time.h>
#include <stdlib.h>

#define FILL_CHAR 'j'

int udp_client_start(const char* server_ip, int port, time_t timeout_s) {
    int sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock == -1) {
        perror("opening datagram socket");
        return -1;
    }

    struct timeval timeout;
    timeout.tv_sec = timeout_s;
    timeout.tv_usec = 0;


    if (setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout)) < 0){
        perror("Error setting timeout for socket.");
        close(sock);
        return -1;
    }

    struct sockaddr_in server;
    memset(&server, 0, sizeof(server));

    server.sin_family = AF_INET;
    server.sin_port = htons(port);

    if (inet_pton(AF_INET, server_ip, &server.sin_addr) <= 0) {
        printf("Error converting IP to binary network format");
        close(sock);
        return -1;
    }

    //using connect to remember the server address
    if (connect(sock, (struct sockaddr*)&server, sizeof(server)) == -1) {
        perror("Error in UDP connect");
        close(sock);
        return -1;
    }

    return sock;
}

int udp_send(int sock, size_t buffer_size, const void* buffer) {

    ssize_t size;

    do {
        size = send(sock, (const char*)buffer, buffer_size ,0);
    } while(size == -1 && errno == EINTR);

    if (size == -1){
        perror("Error sending data");
        return -1;
    }

    if ((size_t)size != buffer_size){
        printf("The whole datagram was not sent");
        return -1;
    }
    return 0;
}

int udp_recv(int sock, size_t buffer_size, void* buffer) {
    ssize_t size;

    do {
    size = recv(sock, buffer, buffer_size, 0);
    } while(size == -1 && errno == EINTR);

    if (size < 0){
        if(errno == EAGAIN || errno ==  EWOULDBLOCK){
            perror("Timeout on socket");
            return -1;
        }
        perror("Error recieving data");
        return -1;
    }

    return size;
}

int prepare_message(size_t buffer_size, void* buffer, int sequence) {
    int header_len = snprintf(buffer, buffer_size, "%d|%d|",(int)time(NULL) ,sequence);

    if(header_len < 0){
        printf("Error writing to buffer\n");
        return -1;
    }

    if((size_t)header_len > buffer_size){
        printf("Header is bigger than the buffer\n");
        return -1;
    }

    memset((char*)buffer + header_len, FILL_CHAR, buffer_size - header_len);

    return 0;
}

long parse_response(size_t buffer_size, void* buffer){
    if(buffer_size <= 0){
        printf("Buffer size can't be 0 or smaller");
        return -1;
    }

    ((char*)buffer)[buffer_size - 1] = '\0';

    char* number_end;
    long sequence = strtol((char*)buffer + 3, &number_end, 10);

    if(sequence < 0){
        printf("Error when parsing server's response");
        return -1;
    }

    return sequence;
}