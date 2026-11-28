import socket
import sys

HOST="127.0.0.1"
BUFSIZE = 65535 #max size of ipv4 packet
RECV_CHAR = 'j'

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

def parse_message(data: bytes) -> tuple[int, int, bytes] | None:
    try:
        timestamp, sequence, payload = data.split(b'|', 2)

        timestamp = int(timestamp)
        sequence = int(sequence)

        return timestamp, sequence, payload
    except (ValueError, TypeError) as e:
        return None

def verify_message(timestamp, sequence, payload) -> bool:
    if timestamp < 0 or sequence < 0:
        return False

    for byte in payload:
        if byte != ord(RECV_CHAR):
            return False

    return True