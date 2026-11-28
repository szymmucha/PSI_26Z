from udp_server import *

DEFAULT_PORT = 8080
RESPONSE_MESSAGE = 'OK'

def main():
    sock = udp_server_start(DEFAULT_PORT)
    good_message = True

    while good_message:
        data, address = udp_recv(sock)

        good_message = verify_message(data)
        udp_send(sock, address, RESPONSE_MESSAGE)

if __name__ == "__main__":
    main()