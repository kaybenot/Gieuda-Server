#include "Server/Server.hpp"
#include "Core/Cli.hpp"

Server server;
Cli server_cli;

int main() {
    server_cli.initialize();

    server.run();

    server_cli.run();

    server.stop();

    std::quick_exit(0);
}