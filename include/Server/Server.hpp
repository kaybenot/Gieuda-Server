#pragma once
#include "Core/LoginHandler.hpp"
#include "Core/Database.hpp"
#include <thread>

#include "Core/GameSocketHandler.hpp"

class Server {
    Database database;
    std::unique_ptr<uWS::App> app;
    Auth auth;
    LoginHandler login_handler;
    GameSocketHandler game_socket_handler;
    Config config;
    std::thread server_thread;
    bool running = false;

    void server_loop();
    void initialize();

public:
    Server();

    void run();
    void stop();
};