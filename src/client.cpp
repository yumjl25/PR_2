#include "client.hpp"
#include "protocol.hpp"

#include <string>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

using namespace std;

Client::Client(const string& host, uint16_t port) : clientSocket(-1), host(host), port(port) {}

Client::~Client(){
    if (clientSocket != -1){
        close(clientSocket);
    }
}

bool Client::connectToServer(){
    clientSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (clientSocket == - 1){
        cerr << "Socket creation failed" << endl;
        return false;
    }

    sockaddr_in address{};

    address.sin_family = AF_INET;
    address.sin_port = htons(port);

    if (inet_pton(AF_INET, host.c_str(), &address.sin_addr) != 1){
        cerr << "Invalid server address" << endl;
        return false;
    }

    if (connect(clientSocket, reinterpret_cast<sockaddr*>(&address), sizeof(address)) == -1){
        cerr << "Connection failed" << endl;
        return false;
    }
    cout << "Connected to server" << endl;
    return true;
}

bool Client::sendMessage(const string& message){
    if (clientSocket == -1){
        return false;
    }

    return Protocol::sendMessage(clientSocket, message);
}

bool Client::receiveMessage(string& message){
    if (clientSocket == -1){
        return false;
    }

    return Protocol::receiveMessage(clientSocket, message);
}