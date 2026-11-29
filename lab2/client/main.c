#include "udp_client.h"
#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <unistd.h>
#include <sys/time.h>
#include <time.h>
#include <stddef.h>

#define DEFAULT_IP "172.21.31.2"
#define DEFAULT_PORT 8080
#define RESPONSE_BUFSIZE 200
#define MAX_SIZE 70000
#define TIMEOUT 10

int main(int argc, char *argv[])
{
    const char* server_ip = argc >= 2 ? argv[1] : DEFAULT_IP;
    int port = argc >= 3 ? atoi(argv[2]) : DEFAULT_PORT;

    time_t timeout = 10;

    int serverfd = udp_client_start(server_ip, port, timeout);
    if (serverfd == -1) {
        return -1;
    }

    printf("Connected to server %s:%d\n", server_ip, port);
    fflush(stdout);

    size_t buffer_size = 100;
    uint8_t *response_buf = malloc(RESPONSE_BUFSIZE);
    if(response_buf == NULL){
        perror("Failed to allocate response buffer");
        return -1;
    }
    int sequence = 0;

    while(buffer_size <= MAX_SIZE){
        uint8_t *buf = malloc(buffer_size);
        if(buf == NULL){
            perror("Failed to allocate buffer for message");
            break;
        }

        int msg = prepare_message(buffer_size, buf, sequence);
        if(msg < 0){
            printf("Failed to prepare message");
            free(buf);
            break;
        }

        if(udp_send(serverfd, buffer_size, buf) < 0){
            perror("Error when sending message");
            free(buf);
            break;
        }

        int receive = udp_recv(serverfd, RESPONSE_BUFSIZE, response_buf);
        if(receive < 0){
            printf("Server responded with an invalid response");
            break;
        }

        long recieved_sequence = parse_response(RESPONSE_BUFSIZE, response_buf);
        if(recieved_sequence == (long)sequence) {
        printf("Buffer of size %ld bytes: success\n", buffer_size);
        } else {
            printf("Buffer of size %ld bytes: failed\n", buffer_size);
        }

        free(buf);

        sequence++;
        buffer_size+=100;

    }

    free(response_buf);
    close(serverfd);
    printf("Ending client...");
}