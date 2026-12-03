#include "server.hpp"
#include "protocol.hpp"
#include "requesthandler.hpp"
#include <iostream>
#include <string>
#include <cerrno>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>

using namespace std;

Server::Server(uint16_t port, Schema* schema, Storage* storage) : serverSocket(-1), port(port), schema(schema), storage(storage) {}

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
            if (errno == EINTR){
                continue;
            }
            cerr << "Accepted failed" << endl;
            break;
        }

        cout << "Client connected" << endl;

        handleClient(clientSocket);
    }
}

void Server::handleClient(int clientSocket){
    RequestHandler handler(schema, storage);
    string message;

    while(Protocol::receiveMessage(clientSocket, message)){
        cout << "Message received: " << message << endl;
        
        string response = handler.handleRequest(message);

        if (!Protocol::sendMessage(clientSocket, response)){
            cerr << "Send failed" << endl;
            break;
        }
    }
    close(clientSocket);

    cout << "Client disconnected" << endl;
}