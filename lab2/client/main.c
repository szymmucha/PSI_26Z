#include "udp_client.h"
#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <unistd.h>
#include <sys/time.h>
#include <time.h>
#include <stddef.h>
#include <inttypes.h>

#define DEFAULT_IP "172.21.31.2"
#define DEFAULT_PORT 8080
#define RESPONSE_BUFSIZE 200
#define MAX_SIZE 70000
#define TIMEOUT 10
#define DEFAULT_BUFSIZE 100
#define DEFAULT_INCREMENT 100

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

    int err = prepare_message(msg_buffer_size, buf, sequence);
    if(err < 0){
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

int increasing_buf_size_loop(int serverfd, void* response_buf, size_t start_size, int increment){

    int sequence = 0;
    double delta_time = 0;

    printf("Payload size;Datagram size;Delta time\n");

    while(start_size <= MAX_SIZE){
        int valid_response = send_recieve(serverfd, response_buf, start_size, sequence, &delta_time);

        if(valid_response < 0){
            printf("Error in send and recieve\n");
            return -1;
        }

        size_t datagram_size = start_size + 8;
        printf("%ld;%ld;%f\n", start_size, datagram_size, delta_time);
        fflush(stdout);
        sequence++;
        start_size+=increment;

    }

    return 0;

}

int single_datagram(int serverfd, void* response_buf, size_t buffer_size) {
    double delta_time = 0;
    int sequence = 0;

    int valid_response = send_recieve(serverfd, response_buf, buffer_size, sequence, &delta_time);

    if(valid_response < 0) {
            printf("Error in send and recieve\n");
            return -1;
    }

    size_t datagram_size = buffer_size + 8;
    printf("Received valid response for payload: %ld B, datagram %ld B\n", buffer_size, datagram_size);
    printf("Response time: %f\n", delta_time);
    fflush(stdout);

    return 0;
}

int main(int argc, char *argv[])
{
    char* bufsize_end;
    size_t buffer_size = argc >= 3 ? strtoumax(argv[2], &bufsize_end, 10) : DEFAULT_BUFSIZE;
    int increment = argc >=4 ? atoi(argv[3]) : DEFAULT_INCREMENT;
    const char* server_ip = argc >= 5 ? argv[4] : DEFAULT_IP;
    int port = argc >= 6 ? atoi(argv[5]) : DEFAULT_PORT;

    time_t timeout = 10;

    int serverfd = udp_client_start(server_ip, port, timeout);
    if (serverfd == -1) {
        return -1;
    }

    uint8_t *response_buf = malloc(RESPONSE_BUFSIZE);

    if(response_buf == NULL){
        perror("Failed to allocate response buffer\n");
        return -1;
    }

    printf("Connected to server %s:%d\n", server_ip, port);
    fflush(stdout);

    if(strcmp(argv[1], "loop") == 0){
        increasing_buf_size_loop(serverfd, response_buf, buffer_size, increment);
    }else{
        single_datagram(serverfd, response_buf, buffer_size);
    }

    free(response_buf);
    close(serverfd);
    printf("Ending client...\n");
    return 0;

}

