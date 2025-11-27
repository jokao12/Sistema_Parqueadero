#include <iostream>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <ctime>
#include <string>
#include <thread>
#include <chrono>
#include "placa_lib.h"

#pragma comment(lib, "ws2_32.lib")
#define PORT 8080
#define SERVER_IP "127.0.0.1"

int main() {
    WSADATA wsaData;
    SOCKET sock = INVALID_SOCKET;
    struct sockaddr_in serv_addr;

    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        std::cerr << "Error al inicializar Winsock" << std::endl;
        return 1;
    }

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == INVALID_SOCKET) {
        std::cerr << "Error al crear socket" << std::endl;
        WSACleanup();
        return 1;
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    serv_addr.sin_addr.s_addr = inet_addr(SERVER_IP);

    if (connect(sock, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) == SOCKET_ERROR) {
        std::cerr << "Error al conectar" << std::endl;
        closesocket(sock);
        WSACleanup();
        return 1;
    }

    // Enviar datos de ingreso
    for (int i = 0; i < 10; i++) {
        std::string placa = generarPlaca();
        int posicion = rand() % 50 + 1;
        time_t now = time(0);
        char* dt = ctime(&now);
        std::string mensaje = "INGRESO | Placa: " + placa + " | Posicion: " + std::to_string(posicion) + " | Hora: " + dt;
        send(sock, mensaje.c_str(), mensaje.size(), 0);
        std::this_thread::sleep_for(std::chrono::seconds(5));
    }

    std::this_thread::sleep_for(std::chrono::seconds(10));

    // Enviar datos de salida
    for (int i = 0; i < 10; i++) {
        std::string placa = generarPlaca();
        int posicion = rand() % 50 + 1;
        time_t now = time(0);
        char* dt = ctime(&now);
        std::string mensaje = "SALIDA | Placa: " + placa + " | Posicion: " + std::to_string(posicion) + " | Hora: " + dt;
        send(sock, mensaje.c_str(), mensaje.size(), 0);
        std::this_thread::sleep_for(std::chrono::seconds(5));
    }

    closesocket(sock);
    WSACleanup();
    return 0;
}
