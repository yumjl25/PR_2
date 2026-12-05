#ifndef SERVER_HPP
#define SERVER_HPP

#include <cstdint>
#include <mutex>
#include <thread>
#include <condition_variable>
#include "schema.hpp"
#include "storage.hpp"
#include "queue.hpp"
#include "writerequest.hpp"

class Server{
private:
    int serverSocket;
    uint16_t port;
    void handleClient(int clientSocket);

    Schema* schema;
    Storage* storage;

    std::mutex databaseMutex;

    static constexpr int WORKER_COUNT = 5;
    std::thread workers[WORKER_COUNT];
    Queue<int> connectionQueue;

    std::mutex queueMutex;
    std::condition_variable queueCondition;

    bool running;
    void workerLoop();
    void stopWorkers();

    Queue<WriteRequest*> writeQueue;

    std::thread writeWorkers;
    std::mutex writeQueueMutex;
    std::condition_variable writeQueueCondition;

    bool writeRunning;
    void writeWorkerLoop();
    bool isWriteRequest(const std::string& message);
    std::string executeWriteRequest(const std::string& message); 

public:
    Server(uint16_t port, Schema* schema, Storage* storage);
    ~Server();
    bool start();
    void run();

    Server(const Server&) = delete;
    Server& operator=(const Server&) = delete;
};

#endif

