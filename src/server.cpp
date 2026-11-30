#include "server.hpp"
#include <iostream>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>

using namespace std;

Server::Server(uint16_t port) : serverSocket(-1), port(port) {}
Server::~Server(){
    if (serverSocket != -1){
        close(serverSocket);
    }
}

bool Server::start(){
    serverSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (serverSocket == -1){
        cerr << "Socket creation failed" << endl;
        return false;
    }

    int opt = 1;

    if (setsockopt(serverSocket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) == -1){
        cerr << "Setsockopt failed" << endl;
        return false;
    }

    sockaddr_in address{};

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = htonl(INADDR_ANY);
    address.sin_port = htons(port);

    if (bind(serverSocket, reinterpret_cast<sockaddr*>(&address), sizeof(address)) == -1){
        cerr << "Bind failed" << endl;
        return false;
    }

    if (listen(serverSocket, 10) == -1){
        cerr << "Listen failed" << endl;
        return false;
    }

    cout << "Server started on port " << port << endl;
    return true;
}

void Server::run(){
    if (serverSocket == - 1){
        return;
    }

    while(true){
        int clientSocket = accept(serverSocket, nullptr, nullptr);

        if (clientSocket == -1){
            cerr << "Accept failed" << endl;
            continue;
        }

        cout << "Client connected" << endl;

        char buffer[1024];

        ssize_t received = recv(clientSocket, buffer, sizeof(buffer) - 1, 0);
        if (received > 0){
            buffer[received] = '\0';

            cout << "Received: " << buffer << endl;

            const char response[] = "Message received\n";

            if (send(clientSocket, response, sizeof(response) - 1, MSG_NOSIGNAL) == -1) {
                cerr << "Send failed" << endl;
            }
        }
        else if (received == 0){
            cout << "Client disconnected\n";
        }
        else {
            cerr << "Receive failed\n";
        }

        close(clientSocket);
    }
}