#include "Server/Server.hpp"
#include <spdlog/spdlog.h>
#include <thread>

void Server::server_loop() {
    initialize();

    app->run();
}

void Server::initialize() {
    config.initialize("server", toml::table{
        {"game_port", "9001"}
    });
    auth.initialize();
    database.connect();
    app = std::make_unique<uWS::App>();
    login_handler.register_routes(*app);
    game_socket_handler.register_routes(*app);

    app->listen(std::stoi(config.get("game_port")), [this](const auto * listen_socket) {
        if (listen_socket) {
            spdlog::info("Listening on port {}", config.get("game_port"));
        }
        else {
            spdlog::error("Failed to listen on port {}", config.get("game_port"));
        }
    });

    running = true;
}

Server::Server() : login_handler(database, auth), game_socket_handler(auth) {}

void Server::run() {
    server_thread = std::thread(&Server::server_loop, this);
}

void Server::stop() {
    running = false;

    if (server_thread.joinable()) {
        server_thread.join();
    }
}
