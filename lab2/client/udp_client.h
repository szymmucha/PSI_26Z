#ifndef UDP_CLIENT_H
#define UDP_CLIENT_H

#include <time.h>
#include <stddef.h>

int udp_client_start(const char* server_ip, int port, time_t timeout_s);
int udp_send(int sock, size_t buffer_size, const void* buffer);
int udp_recv(int sock, size_t buffer_size, void* buffer);
int prepare_message(size_t buffer_size, void* buffer, int sequence);
long parse_response(size_t buffer_size, void* buffer);

#endif