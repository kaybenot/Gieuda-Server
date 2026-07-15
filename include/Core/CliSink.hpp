#pragma once
#include <cli/loopscheduler.h>
#include <iostream>
#include <spdlog/sinks/base_sink.h>
#include <spdlog/sinks/sink.h>

template<typename Mutex>
class CliSink : public spdlog::sinks::base_sink<Mutex> {
    cli::LoopScheduler& scheduler;

public:
    explicit CliSink(cli::LoopScheduler& scheduler) : scheduler(scheduler) {}

protected:
    void sink_it_(const spdlog::details::log_msg& msg) override {
        spdlog::memory_buf_t formatted;
        this->formatter_->format(msg, formatted);
        std::string log_str(formatted.data(), formatted.size());

        scheduler.Post([log_str]() {
            std::cout << "\r" << log_str;
            std::cout << "> " << std::flush;
        });
    }

    void flush_() override {
        scheduler.Post([]() {
            std::cout << std::flush;
        });
    }
};