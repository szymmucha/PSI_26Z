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

int send_recieve(int serverfd, void* response_buf, size_t msg_buffer_size, int sequence, double* delta_time) {
    uint8_t *buf = malloc(msg_buffer_size);

    if(delta_time == NULL) {
        printf("Delta time cant be nullptr");
        return -1;
    }

    if(buf == NULL){
        perror("Failed to allocate buffer for message");
        return -1;
    }

    int msg = prepare_message(msg_buffer_size, buf, sequence);
    if(msg < 0){
        printf("Failed to prepare message");
        free(buf);
        return -1;
    }

    struct timeval stop, start;
    gettimeofday(&start, NULL);

    if(udp_send(serverfd, msg_buffer_size, buf) < 0){
        perror("Error when sending message");
        free(buf);
        return -1;
    }

    int receive = udp_recv(serverfd, RESPONSE_BUFSIZE, response_buf);

    gettimeofday(&stop, NULL);


    *delta_time = (stop.tv_sec - start.tv_sec) * 1000000 + stop.tv_usec - start.tv_usec;

    if(receive < 0){
        printf("Server responded with an invalid response");
        return -1;
    }

    long recieved_sequence = parse_response(RESPONSE_BUFSIZE, response_buf);

    free(buf);
    return (recieved_sequence == (long)sequence);
}

int increasing_buf_size_loop(int serverfd){
    size_t buffer_size = 100;
    uint8_t *response_buf = malloc(RESPONSE_BUFSIZE);
    if(response_buf == NULL){
        perror("Failed to allocate response buffer");
        return -1;
    }

    int sequence = 0;
    double delta_time = 0;

    printf("Payload size;Datagram size;Delta time\n");

    while(buffer_size <= MAX_SIZE){
        int valid_response = send_recieve(serverfd, response_buf, buffer_size, sequence, &delta_time);

        if(valid_response < 0){
            printf("Error in send and recieve\n");
            break;
        }

        size_t datagram_size = buffer_size + 8;
        printf("%ld;%ld;%f\n", buffer_size, datagram_size, delta_time);
        sequence++;
        buffer_size+=100;

    }

    free(response_buf);
    close(serverfd);
    printf("Ending client...\n");
    return 0;
}

int single_datagram(int serverfd){
    return 0;
}

int main(int argc, char *argv[])
{
    const char* server_ip = argc >= 3 ? argv[2] : DEFAULT_IP;
    int port = argc >= 4 ? atoi(argv[3]) : DEFAULT_PORT;

    time_t timeout = 10;

    int serverfd = udp_client_start(server_ip, port, timeout);
    if (serverfd == -1) {
        return -1;
    }

    printf("Connected to server %s:%d\n", server_ip, port);
    fflush(stdout);

    if(strcmp(argv[1], "loop") == 0){
        increasing_buf_size_loop(serverfd);
    }else{
        single_datagram(serverfd);
    }

}

