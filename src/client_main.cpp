#include "client.hpp"
#include <iostream>
#include <string>

int main() {
    Client client("127.0.0.1", 8080);

    if (!client.connectToServer()) {
        return 1;
    }

    std::string message;

    std::cout << "Enter message: ";
    std::getline(std::cin, message);

    if (message.empty()) {
        return 1;
    }

    if (!client.sendMessage(message)) {
        return 1;
    }

    std::string response;

    if (!client.receiveMessage(response)) {
        return 1;
    }

    std::cout << "Server response: " << response;

    return 0;
}