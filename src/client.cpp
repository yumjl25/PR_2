#include "client.hpp"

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

    size_t totalSent = 0;

    while (totalSent < message.size()){
        ssize_t sent = send(clientSocket, message.c_str() + totalSent, message.size() - totalSent, MSG_NOSIGNAL);
        if (sent <= 0){
            cerr << "Send failed" << endl;
            return false;
        }
        totalSent += sent;
    }
    return true;
}

bool Client::receiveMessage(string& message){
    if (clientSocket == -1){
        return false;
    }

    message.clear();

    char buffer[1024];

    while(true){
        ssize_t received = recv(clientSocket, buffer, sizeof(buffer), 0);
        if (received < 0){
            cerr << "Receive failed" << endl;
            return false;
        }
        if (received == 0){
            break;
        }
        message.append(buffer, received);
    }
    return !message.empty();
}