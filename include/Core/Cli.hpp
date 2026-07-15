#pragma once
#include "Core/CliSink.hpp"
#include "Server/Server.hpp"
#include <cli/cli.h>
#include <cli/clilocalsession.h>

class Cli {
    cli::LoopScheduler scheduler;
    std::unique_ptr<cli::Cli> cli;
    std::unique_ptr<cli::CliLocalTerminalSession> session;

    void change_to_async_sink();
    static void change_to_sync_sink();

public:
    void initialize();
    void run();
};