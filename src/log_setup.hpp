#pragma once

#include <memory>

#include <spdlog/pattern_formatter.h>
#include <spdlog/sinks/ansicolor_sink.h>
#include <spdlog/sinks/stdout_color_sinks.h>
#include <spdlog/spdlog.h>

namespace ssphere::log {

// Custom pattern flag 'n': renders the level as TRC/DBG/INF/WRN/ERR/CRT
class short_level_flag final : public spdlog::custom_flag_formatter {
public:
    void format(
        const spdlog::details::log_msg& msg,
        const std::tm&,
        spdlog::memory_buf_t& dest) override {
        const char* name = "??";
        switch (msg.level) {
            case spdlog::level::trace: name = "TRC"; break;
            case spdlog::level::debug: name = "DBG"; break;
            case spdlog::level::info:  name = "INF"; break;
            case spdlog::level::warn:  name = "WRN"; break;
            case spdlog::level::err:   name = "ERR"; break;
            case spdlog::level::critical: name = "CRT"; break;
            default: break;
        }
        dest.append(name, name + 3);
    }

    std::unique_ptr<custom_flag_formatter> clone() const override {
        return std::make_unique<short_level_flag>();
    }
};

// Configure the default logger: forced ANSI colors, [HH:MM:SS] [INF] pattern,
// INFO blue, WARN red.
inline void setup_console_logger() {
    auto console = spdlog::stdout_color_mt("console", spdlog::color_mode::always);
    spdlog::set_default_logger(console);
    spdlog::set_level(spdlog::level::debug);

    auto formatter = std::make_unique<spdlog::pattern_formatter>();
    formatter->add_flag<short_level_flag>('n');
    formatter->set_pattern("[%H:%M:%S] [%^%n%$] %v");
    console->set_formatter(std::move(formatter));

#ifndef _WIN32
    if (auto sink = std::dynamic_pointer_cast<spdlog::sinks::ansicolor_stdout_sink_mt>(
            console->sinks()[0])) {
        sink->set_color(spdlog::level::info, "\033[34m");
        sink->set_color(spdlog::level::warn, "\033[31m");
    }
#endif
}

}  // namespace ssphere::log