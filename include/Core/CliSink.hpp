#pragma once

#include <cli/loopscheduler.h>
#include <iostream>
#include <spdlog/sinks/base_sink.h>
#include <string>

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

template <typename Mutex>
class CliSink : public spdlog::sinks::base_sink<Mutex> {
    cli::LoopScheduler& scheduler;

#ifdef _WIN32
    static WORD get_win_color(spdlog::level::level_enum level) {
        switch (level) {
            case spdlog::level::trace:    return FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE;
            case spdlog::level::debug:    return FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY;
            case spdlog::level::info:     return FOREGROUND_GREEN | FOREGROUND_INTENSITY;
            case spdlog::level::warn:     return FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY;
            case spdlog::level::err:      return FOREGROUND_RED | FOREGROUND_INTENSITY;
            case spdlog::level::critical: return BACKGROUND_RED | FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY;
            default:                      return FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE;
        }
    }
#else
    static std::string get_ansi_color(spdlog::level::level_enum level) {
        switch (level) {
            case spdlog::level::trace:    return "\033[37m";
            case spdlog::level::debug:    return "\033[36m";
            case spdlog::level::info:     return "\033[32m";
            case spdlog::level::warn:     return "\033[33m\033[1m";
            case spdlog::level::err:      return "\033[31m\033[1m";
            case spdlog::level::critical: return "\033[97m\033[41m\033[1m";
            default:                      return "\033[0m";
        }
    }
#endif

public:
    explicit CliSink(cli::LoopScheduler& scheduler) : scheduler(scheduler) {}

protected:
    void sink_it_(const spdlog::details::log_msg& msg) override {
        spdlog::memory_buf_t formatted;
        this->formatter_->format(msg, formatted);

        std::string prefix, color_part, suffix;

        if (msg.color_range_end > msg.color_range_start) {
            prefix = std::string(formatted.data(), msg.color_range_start);
            color_part = std::string(formatted.data() + msg.color_range_start, msg.color_range_end - msg.color_range_start);
            suffix = std::string(formatted.data() + msg.color_range_end, formatted.size() - msg.color_range_end);
        } else {
            prefix = std::string(formatted.data(), formatted.size());
        }

        spdlog::level::level_enum msg_level = msg.level;

        scheduler.Post([prefix, color_part, suffix, msg_level]() {
            std::cout << "\r" << prefix << std::flush;

            if (!color_part.empty()) {
#ifdef _WIN32
                const HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
                CONSOLE_SCREEN_BUFFER_INFO consoleInfo;
                WORD saved_attributes = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE;

                if (GetConsoleScreenBufferInfo(hConsole, &consoleInfo)) {
                    saved_attributes = consoleInfo.wAttributes;

                    SetConsoleTextAttribute(hConsole, get_win_color(msg_level));
                }

                std::cout << color_part << std::flush;

                SetConsoleTextAttribute(hConsole, saved_attributes);
#else
                std::cout << get_ansi_color(msg_level) << color_part << "\033[0m" << std::flush;
#endif
            }

            std::cout << suffix << "> " << std::flush;
        });
    }

    void flush_() override {
        scheduler.Post([]() {
            std::cout << std::flush;
        });
    }
};