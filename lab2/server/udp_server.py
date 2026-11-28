import socket
import sys

HOST="127.0.0.1"
BUFSIZE = 65535 #max size of ipv4 packet

def udp_server_start(port: int) -> socket.socket:
    sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
    sock.bind((HOST, port))
    return sock


def udp_recv(sock: socket.socket) -> tuple[bytes, tuple[str, int]]:
    data_address = sock.recvfrom( BUFSIZE )
    data = data_address[0]
    if not data:
        print("Received empty datagram")

    return data_address

def udp_send(sock: socket.socket, address: tuple[str, int], data: bytes) -> None:
    sock.sendto(data, address)