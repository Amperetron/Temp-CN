import os
import socket
import threading
import time

HOST = '127.0.0.1'  # localhost
PORT = 65432        # arbitrary non-privileged port


def start_server():
    with socket.socket(socket.AF_INET, socket.SOCK_STREAM) as server_socket:
        server_socket.bind((HOST, PORT))
        server_socket.listen()
        print(f"Server listening on {HOST}:{PORT}")

        conn, addr = server_socket.accept()
        with conn:
            print(f"Connected by {addr}")
            filename = conn.recv(1024).decode()

            if os.path.isfile(filename):
                with open(filename, 'r') as f:
                    content = f.read()
                conn.sendall(content.encode())
            else:
                conn.sendall(b"File not found.")


def start_client():
    filename = input("Enter file name to request: ")

    with socket.socket(socket.AF_INET, socket.SOCK_STREAM) as client_socket:
        client_socket.connect((HOST, PORT))
        client_socket.sendall(filename.encode())

        data = client_socket.recv(4096).decode()
        print("\n--- File Content ---")
        print(data)


if __name__ == "__main__":
    server_thread = threading.Thread(target=start_server, daemon=True)
    server_thread.start()

    # Brief pause so the server listening message prints before the input prompt
    time.sleep(0.1)

    start_client()
    server_thread.join(timeout=1.0)
