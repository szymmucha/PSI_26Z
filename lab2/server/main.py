from udp_server import *

DEFAULT_PORT = 8080
RESPONSE_MESSAGE = 'OK'

def main():
    sock = udp_server_start(DEFAULT_PORT)
    good_message = True

    while good_message:
        data, address = udp_recv(sock)

        timestamp, sequence, payload = parse_message(data)
        good_message = verify_message(timestamp, sequence, payload)

        response_message = f"{RESPONSE_MESSAGE}|{sequence}"
        response_message = response_message.encode("utf-8")
        udp_send(sock, address, response_message)

if __name__ == "__main__":
    main()