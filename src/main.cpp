#include "Core/Database.hpp"
#include "Core/CliSink.hpp"
#include <spdlog/spdlog.h>
#include <cli/cli.h>
#include <cli/clilocalsession.h>

Database database;

void server_loop() {
    spdlog::info("Server is starting...");
    database.initialize();
}

int main() {
    auto rootMenu = std::make_unique<cli::Menu>();
    cli::Cli cli(std::move(rootMenu));
    cli::LoopScheduler scheduler;

    try {
        auto custom_sink = std::make_shared<CliSink<std::mutex>>(scheduler);
        auto logger = std::make_shared<spdlog::logger>("server_logger", custom_sink);

        spdlog::set_default_logger(logger);
        spdlog::flush_on(spdlog::level::info);
    }
    catch (const spdlog::spdlog_ex& exception) {
        std::cerr << "Failed to initialize logger: " << exception.what() << std::endl;
        std::exit(1);
    }

    cli::CliLocalTerminalSession session(cli, scheduler, std::cout);

    session.ExitAction([&scheduler](auto &) {
        spdlog::info("Server is shutting down...");
        scheduler.Stop();
    });

    std::thread server_thread(server_loop);

    scheduler.Run();

    if (server_thread.joinable()) {
        server_thread.join();
    }

    std::exit(0);
}