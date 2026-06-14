// client.cpp
#include <iostream>
#include <fstream>
#include <string>
#include <winsock2.h>
#include <ws2tcpip.h>

#pragma comment(lib, "ws2_32.lib") // Vinculación de la librería en MSVC

#define PORT 8080
#define BUFFER_SIZE 1024

using namespace std;

int main(int argc, char const *argv[]) {
    // Validar argumentos de consola
    if (argc != 4) {
        cout << "Uso: client.exe <IP_SERVIDOR> <U/D> <NOMBRE_ARCHIVO>" << endl;
        cout << "U = Subir al servidor (Upload), D = Descargar del servidor (Download)" << endl;
        return -1;
    }

    string server_ip = argv[1];
    char command = argv[2][0];
    string filename = argv[3];

    // Inicializar Winsock (Exclusivo de Windows)
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        cout << "Fallo en WSAStartup" << endl;
        return -1;
    }

    SOCKET clientSocket;
    struct sockaddr_in serv_addr;

    if ((clientSocket = socket(AF_INET, SOCK_STREAM, 0)) == INVALID_SOCKET) {
        cout << "Error en la creacion del socket" << endl;
        WSACleanup();
        return -1;
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);

    // Convertir IP a binario
    if (inet_pton(AF_INET, server_ip.c_str(), &serv_addr.sin_addr) <= 0) {
        cout << "Direccion invalida / No soportada" << endl;
        return -1;
    }

    if (connect(clientSocket, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        cout << "Fallo en la conexion al servidor" << endl;
        return -1;
    }

    // Enviar Comando y Nombre de Archivo
    send(clientSocket, &command, 1, 0);
    Sleep(100); // Pequeña pausa para evitar union de paquetes (TCP stream)
    send(clientSocket, filename.c_str(), filename.length(), 0);
    Sleep(100);

    char buffer[BUFFER_SIZE] = {0};

    if (command == 'U') {
        // Subir archivo al servidor
        ifstream infile(filename, ios::binary);
        if (!infile) {
            cout << "Error al abrir archivo local." << endl;
            closesocket(clientSocket);
            WSACleanup();
            return -1;
        }
        cout << "Subiendo archivo..." << endl;
        while (infile.read(buffer, BUFFER_SIZE) || infile.gcount() > 0) {
            send(clientSocket, buffer, infile.gcount(), 0);
        }
        infile.close();
        cout << "Archivo subido con exito." << endl;

    } else if (command == 'D') {
        // Descargar archivo del servidor
        cout << "Descargando archivo..." << endl;
        ofstream outfile(filename, ios::binary);
        int bytesRead;
        while ((bytesRead = recv(clientSocket, buffer, BUFFER_SIZE, 0)) > 0) {
            outfile.write(buffer, bytesRead);
        }
        outfile.close();
        cout << "Archivo descargado con exito." << endl;
    } else {
        cout << "Comando no reconocido." << endl;
    }

    closesocket(clientSocket);
    WSACleanup();
    return 0;
}