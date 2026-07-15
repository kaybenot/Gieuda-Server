#pragma once
#include "Core/Database.hpp"
#include <thread>

class Server {
    Database database;
    std::thread server_thread;
    bool running = false;

    void server_loop();
    void initialize();

public:
    void run();
    void stop();
};