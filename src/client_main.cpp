#include "client.hpp"
#include <iostream>
#include <string>

using namespace std;

int main() {
    Client client("127.0.0.1", 8080);

    if (!client.connectToServer()) {
        return 1;
    }

    string message;
    string response;

    while (true){
        cout << "db> ";

        if (!getline(cin, message)){
            break;
        }

        if (message == "exit"){
            break;
        }

        if (message.empty()){
            continue;
        }

        if (!client.sendMessage(message)){
            cerr << "Send failed" << endl;
            break;
        }

        if (!client.receiveMessage(response)){
            cerr << "Receive failed" << endl;
            break;
        }

        cout << response << endl;
    }
    return 0;
}