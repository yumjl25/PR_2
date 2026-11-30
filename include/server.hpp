#ifndef SERVER_HPP
#define SERVER_HPP

#include <cstdint>

class Server{
private:
    int serverSocket;
    uint16_t port;
public:
    explicit Server(uint16_t port);
    ~Server();
    bool start();
    void run();

    Server(const Server&) = delete;
    Server& operator=(const Server&) = delete;
};

#endif

