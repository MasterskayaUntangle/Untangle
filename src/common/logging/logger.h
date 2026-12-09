#pragma once

#include "spdlog/spdlog.h"

#include <memory>
#include <string>
#include <string_view>

#define LOG_TRACE(...) SPDLOG_TRACE(__VA_ARGS__)
#define LOG_DEBUG(...) SPDLOG_DEBUG(__VA_ARGS__)
#define LOG_INFO(...) SPDLOG_INFO(__VA_ARGS__)
#define LOG_WARN(...) SPDLOG_WARN(__VA_ARGS__)
#define LOG_ERROR(...) SPDLOG_ERROR(__VA_ARGS__)

namespace common::logging {
    enum class LogLevel {

        Trace,
        Debug,
        Info,
        Warn,
        Error

    };

    class Logger {
    public:
        /**
         * @brief Initializes the logger.
         * @param app_name Name of the application, used to identify the logger.
         * @param log_file Path to the log file, or empty for console-only output.
         * @param min_level Minimum severity level to log.
         * @param enable_console Whether Debug builds also write to the console.
         * @param async Whether to use asynchronous logging.
         * Debug builds use min_level and may use the console; Release builds
         * write to the file only and start at Warn level, so require a file path.
         */
        static void init(std::string_view app_name,
                         std::string_view log_file,
                         LogLevel min_level,
                         bool enable_console,
                         bool async);

        /**
         * @brief Writes a trace-level message.
         * @param msg Message to log.
         */
        static void trace(const std::string& msg);

        /**
         * @brief Writes a debug-level message.
         * @param msg Message to log.
         */
        static void debug(const std::string& msg);

        /**
         * @brief Writes an info-level message.
         * @param msg Message to log.
         */
        static void info(const std::string& msg);

        /**
         * @brief Writes a warning-level message.
         * @param msg Message to log.
         */
        static void warn(const std::string& msg);

        /**
         * @brief Writes an error-level message.
         * @param msg Message to log.
         */
        static void error(const std::string& msg);

        /**
         * @brief Flushes and shuts down the logger.
         */
        static void shutdown();

        /**
         * @brief Changes the minimum severity level of the active logger.
         * @note This overrides the profile's initial level until reinitialization.
         * @param level New minimum severity level.
         */
        static void setLevel(LogLevel level);

    private:
        static std::shared_ptr<spdlog::logger> logger_;
    };
}
