#include <iostream>
#include <winsock2.h>
#include <ws2tcpip.h>
#pragma comment(lib, "ws2_32.lib")
#define PORT 8080

int main() {
    WSADATA wsaData;
    SOCKET servidor_fd, nuevo_socket;
    struct sockaddr_in direccion;
    int addrlen = sizeof(direccion);
    char buffer[2048] = {0};

    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        std::cerr << "Error Winsock" << std::endl;
        return 1;
    }

    servidor_fd = socket(AF_INET, SOCK_STREAM, 0);
    direccion.sin_family = AF_INET;
    direccion.sin_addr.s_addr = INADDR_ANY;
    direccion.sin_port = htons(PORT);

    bind(servidor_fd, (struct sockaddr*)&direccion, sizeof(direccion));
    listen(servidor_fd, 3);
    std::cout << "Servidor escuchando en puerto " << PORT << std::endl;

    nuevo_socket = accept(servidor_fd, (struct sockaddr*)&direccion, &addrlen);
    while (true) {
        int valread = recv(nuevo_socket, buffer, sizeof(buffer), 0);
        if (valread > 0) {
            buffer[valread] = '\0';
            std::cout << "Recibido: " << buffer << std::endl;
        }
    }

    closesocket(nuevo_socket);
    closesocket(servidor_fd);
    WSACleanup();
    return 0;
}
