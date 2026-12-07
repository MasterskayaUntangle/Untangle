#include "spdlog/spdlog.h"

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
         * @param log_file Path to the log file.
         * @param min_level Minimum severity level to log.
         * @param enable_console Whether to also write log messages to the console.
         * @param async Whether to use asynchronous logging.
         */
        static void init(std::string_view app_name,
                         std::string_view log_file,
                         LogLevel min_level,
                         bool enable_console,
                         bool async);

        /**
         * @brief Shuts down the logger.
         */
        static void shutdown();

        /**
         * @brief Changes the minimum severity level of the logger.
         * @param level New minimum severity level.
         */
        static void setLevel(LogLevel level);
    };
}
