#ifndef SERVER_HPP
#define SERVER_HPP

#include <cstdint>
#include "schema.hpp"
#include "storage.hpp"

class Server{
private:
    int serverSocket;
    uint16_t port;
    void handleClient(int clientSocket);

    Schema* schema;
    Storage* storage;

public:
    Server(uint16_t port, Schema* schema, Storage* storage);
    ~Server();
    bool start();
    void run();

    Server(const Server&) = delete;
    Server& operator=(const Server&) = delete;
};

#endif

