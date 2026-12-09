#include "logger.h"

#include "spdlog/async.h"
#include "spdlog/sinks/rotating_file_sink.h"
#include "spdlog/sinks/stdout_color_sinks.h"

#include <filesystem>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

namespace common::logging {
    namespace {
        constexpr std::size_t max_file_size = 5 * 1024 * 1024;
        constexpr std::size_t max_files = 3;
        constexpr auto log_pattern = "[%H:%M:%S.%e] [%^%l%$] [thread %t] %v";

        spdlog::level::level_enum to_spdlog_level(LogLevel level) {
            switch (level) {
                case LogLevel::Trace: return spdlog::level::trace;
                case LogLevel::Debug: return spdlog::level::debug;
                case LogLevel::Info: return spdlog::level::info;
                case LogLevel::Warn: return spdlog::level::warn;
                case LogLevel::Error: return spdlog::level::err;
            }
            throw std::invalid_argument("Unsupported log level");
        }
    }

    std::shared_ptr<spdlog::logger> Logger::logger_ = nullptr;

    void Logger::init(std::string_view app_name,
                      std::string_view log_file,
                      LogLevel min_level,
                      bool enable_console,
                      bool async) {
        if (app_name.empty()) {
            throw std::invalid_argument("Logger app name cannot be empty");
        }
        bool console_enabled = enable_console;
        auto logger_level = to_spdlog_level(min_level);
#ifdef NDEBUG
        console_enabled = false;
        logger_level = spdlog::level::warn;
#endif

        std::vector<spdlog::sink_ptr> sinks;
        if (!log_file.empty()) {
            const std::filesystem::path log_path(log_file);
            if (log_path.has_parent_path()) {
                std::filesystem::create_directories(log_path.parent_path());
            }
            sinks.push_back(std::make_shared<spdlog::sinks::rotating_file_sink_mt>(
                log_path.string(), max_file_size, max_files));
        }
        if (console_enabled) {
            sinks.push_back(std::make_shared<spdlog::sinks::stdout_color_sink_mt>());
        }
        if (sinks.empty()) {
            throw std::invalid_argument("Logger requires a file path or enabled console output");
        }

        std::shared_ptr<spdlog::logger> new_logger;
        if (async) {
            if (!spdlog::thread_pool()) {
                spdlog::init_thread_pool(8192, 1);
            }
            new_logger = std::make_shared<spdlog::async_logger>(
                std::string(app_name),
                sinks.begin(),
                sinks.end(),
                spdlog::thread_pool(),
                spdlog::async_overflow_policy::block);
        } else {
            new_logger = std::make_shared<spdlog::logger>(
                std::string(app_name), sinks.begin(), sinks.end());
        }

        new_logger->set_level(logger_level);
        new_logger->set_pattern(log_pattern);

        if (logger_) {
            spdlog::drop(logger_->name());
        }
        spdlog::register_logger(new_logger);
        spdlog::set_default_logger(new_logger);
        logger_ = std::move(new_logger);
    }

    void Logger::trace(const std::string& msg) {
        if (logger_) {
            logger_->trace(msg);
        }
    }

    void Logger::debug(const std::string& msg) {
        if (logger_) {
            logger_->debug(msg);
        }
    }

    void Logger::info(const std::string& msg) {
        if (logger_) {
            logger_->info(msg);
        }
    }

    void Logger::warn(const std::string& msg) {
        if (logger_) {
            logger_->warn(msg);
        }
    }

    void Logger::error(const std::string& msg) {
        if (logger_) {
            logger_->error(msg);
        }
    }

    void Logger::shutdown() {
        if (logger_) {
            logger_->flush();
        }
        spdlog::shutdown();
        logger_.reset();
    }

    void Logger::setLevel(LogLevel level) {
        if (logger_) {
            logger_->set_level(to_spdlog_level(level));
        }
    }
}
