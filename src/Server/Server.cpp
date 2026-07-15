#include "Server/Server.hpp"

#include <thread>

void Server::server_loop() {
    initialize();

    while (running) {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
}

void Server::initialize() {
    database.connect();

    running = true;
}

void Server::run() {
    server_thread = std::thread(&Server::server_loop, this);
}

void Server::stop() {
    running = false;

    if (server_thread.joinable()) {
        server_thread.join();
    }
}
