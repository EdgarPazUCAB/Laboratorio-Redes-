// server.cpp
#include <iostream>
#include <fstream>
#include <string>
#include <cstring>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define BUFFER_SIZE 1024

using namespace std;

void handleClient(int clientSocket) {
    char buffer[BUFFER_SIZE] = {0};
    
    // 1. Leer el comando del cliente (U = Upload, D = Download)
    recv(clientSocket, buffer, 1, 0);
    char command = buffer[0];

    // 2. Leer el nombre del archivo
    memset(buffer, 0, BUFFER_SIZE);
    recv(clientSocket, buffer, BUFFER_SIZE, 0);
    string filename(buffer);

    if (command == 'U') {
        // Recibir archivo del cliente (Subida)
        cout << "Recibiendo archivo: " << filename << endl;
        ofstream outfile(filename, ios::binary);
        int bytesRead;
        while ((bytesRead = recv(clientSocket, buffer, BUFFER_SIZE, 0)) > 0) {
            outfile.write(buffer, bytesRead);
        }
        outfile.close();
        cout << "Archivo recibido exitosamente." << endl;

    } else if (command == 'D') {
        // Enviar archivo al cliente (Descarga)
        cout << "El cliente solicito: " << filename << endl;
        ifstream infile(filename, ios::binary);
        if (!infile) {
            cout << "Error: Archivo no encontrado." << endl;
            close(clientSocket);
            return;
        }
        while (infile.read(buffer, BUFFER_SIZE) || infile.gcount() > 0) {
            send(clientSocket, buffer, infile.gcount(), 0);
        }
        infile.close();
        cout << "Archivo enviado exitosamente." << endl;
    }
    close(clientSocket);
}

int main() {
    int serverSocket, newSocket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);

    // Crear el socket
    if ((serverSocket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Fallo la creacion del socket");
        return -1;
    }

    // Configurar el socket para reusar el puerto
    setsockopt(serverSocket, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt));

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Bind: enlazar socket al puerto
    if (bind(serverSocket, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Fallo el bind");
        return -1;
    }

    // Listen: escuchar conexiones
    if (listen(serverSocket, 3) < 0) {
        perror("Fallo el listen");
        return -1;
    }

    cout << "Servidor Linux escuchando en el puerto " << PORT << "..." << endl;

    while (true) {
        if ((newSocket = accept(serverSocket, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            perror("Fallo el accept");
            continue;
        }
        cout << "Cliente conectado." << endl;
        handleClient(newSocket);
    }
    return 0;
}
