#include <chrono>
#include <filesystem>
#include <fstream>
#include <gtest/gtest.h>
#include <iterator>
#include <stdexcept>
#include <string>

#include "common/logging/logger.h"

namespace {
struct TemporaryLogFile {
    std::filesystem::path directory;
    std::filesystem::path path;

    TemporaryLogFile() {
        const auto stamp = std::chrono::steady_clock::now().time_since_epoch().count();
        directory = std::filesystem::temp_directory_path() / ("untangle_logger_test_" + std::to_string(stamp));
        path = directory / "nested" / "test.log";
    }

    ~TemporaryLogFile() {
        common::logging::Logger::shutdown();
        std::filesystem::remove_all(directory);
    }

    std::string read() const {
        std::ifstream input(path);
        return {std::istreambuf_iterator<char>(input), std::istreambuf_iterator<char>()};
    }
};
}  // namespace

TEST(LoggerTests, InitializesAndWritesMessagesToTemporaryFile) {
    TemporaryLogFile log;

    common::logging::Logger::init("logger_file_test",
                                  log.path.string(),
                                  common::logging::LogLevel::Trace,
                                  false,
                                  false);
    common::logging::Logger::warn("file output");
    common::logging::Logger::shutdown();

    ASSERT_TRUE(std::filesystem::exists(log.path));
    EXPECT_NE(log.read().find("file output"), std::string::npos);
}

TEST(LoggerTests, WritesToConsoleAndFile) {
#ifdef NDEBUG
    GTEST_SKIP() << "Release profile disables console output";
#else
    TemporaryLogFile log;
    testing::internal::CaptureStdout();
    common::logging::Logger::init("logger_console_test",
                                  log.path.string(),
                                  common::logging::LogLevel::Trace,
                                  true,
                                  false);
    common::logging::Logger::info("console output");
    common::logging::Logger::shutdown();

    EXPECT_NE(testing::internal::GetCapturedStdout().find("console output"), std::string::npos);
    EXPECT_NE(log.read().find("console output"), std::string::npos);
#endif
}

TEST(LoggerTests, RejectsEmptyFilePathWhenConsoleIsEnabled) {
    EXPECT_THROW(
        common::logging::Logger::init("logger_empty_file_test", "", common::logging::LogLevel::Trace, true, false),
        std::invalid_argument);
}

TEST(LoggerTests, SetLevelFiltersMessages) {
    TemporaryLogFile log;

    common::logging::Logger::init("logger_level_test",
                                  log.path.string(),
                                  common::logging::LogLevel::Trace,
                                  false,
                                  false);
    common::logging::Logger::setLevel(common::logging::LogLevel::Error);
    common::logging::Logger::info("filtered output");
    common::logging::Logger::error("error output");
    common::logging::Logger::shutdown();

    const auto contents = log.read();
    EXPECT_EQ(contents.find("filtered output"), std::string::npos);
    EXPECT_NE(contents.find("error output"), std::string::npos);
}

TEST(LoggerTests, AppliesBuildProfileDefaultLevel) {
    TemporaryLogFile log;

    common::logging::Logger::init("logger_profile_test",
                                  log.path.string(),
                                  common::logging::LogLevel::Trace,
                                  false,
                                  false);
    common::logging::Logger::info("profile info");
    common::logging::Logger::warn("profile warning");
    common::logging::Logger::shutdown();

    const auto contents = log.read();
#ifdef NDEBUG
    EXPECT_EQ(contents.find("profile info"), std::string::npos);
#else
    EXPECT_NE(contents.find("profile info"), std::string::npos);
#endif
    EXPECT_NE(contents.find("profile warning"), std::string::npos);
}

TEST(LoggerTests, FlushesAsynchronousMessagesOnShutdown) {
    TemporaryLogFile log;

    common::logging::Logger::init("logger_async_test",
                                  log.path.string(),
                                  common::logging::LogLevel::Trace,
                                  false,
                                  true);
    common::logging::Logger::warn("async output");
    common::logging::Logger::shutdown();

    ASSERT_TRUE(std::filesystem::exists(log.path));
    EXPECT_NE(log.read().find("async output"), std::string::npos);
}

TEST(LoggerTests, FlushesOnErrorBeforeShutdown) {
    TemporaryLogFile log;

    common::logging::Logger::init("logger_flush_test",
                                  log.path.string(),
                                  common::logging::LogLevel::Error,
                                  false,
                                  false);
    common::logging::Logger::error("flush output");

    EXPECT_NE(log.read().find("flush output"), std::string::npos);
    common::logging::Logger::shutdown();
}
