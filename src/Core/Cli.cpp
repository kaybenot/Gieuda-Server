#include "Core/Cli.hpp"
#include <spdlog/spdlog.h>
#include <spdlog/sinks/stdout_color_sinks.h>

void Cli::change_to_async_sink() {
    auto custom_sink = std::make_shared<CliSink<std::mutex>>(scheduler);
    const auto logger = std::make_shared<spdlog::logger>("", custom_sink);

    spdlog::set_default_logger(logger);
    spdlog::flush_on(spdlog::level::info);
}

void Cli::change_to_sync_sink() {
    auto console_sink = std::make_shared<spdlog::sinks::stdout_color_sink_mt>();
    const auto new_logger = std::make_shared<spdlog::logger>("", console_sink);

    spdlog::set_default_logger(new_logger);
    spdlog::flush_on(spdlog::level::info);
}

void Cli::initialize() {
    auto rootMenu = std::make_unique<cli::Menu>();
    cli = std::make_unique<cli::Cli>(std::move(rootMenu));

    try {
        change_to_async_sink();
    }
    catch (const spdlog::spdlog_ex& exception) {
        std::cerr << "Failed to initialize logger: " << exception.what() << std::endl;
        std::exit(1);
    }

    session = std::make_unique<cli::CliLocalTerminalSession>(*cli, scheduler, std::cout);

    session->ExitAction([this](auto &out) {
        change_to_sync_sink();

        spdlog::info("Server is shutting down...");

        this->scheduler.Stop();
    });
}

void Cli::run() {
    scheduler.Run();
}
