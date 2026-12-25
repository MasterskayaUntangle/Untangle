#include <chrono>
#include <filesystem>
#include <fstream>
#include <gtest/gtest.h>
#include <nlohmann/json.hpp>
#include <string>
#include <system_error>

#include "client/config/client_config.h"

class ClientConfigTest : public ::testing::Test {
protected:
    void SetUp() override {
        const auto stamp = std::chrono::steady_clock::now().time_since_epoch().count();

        const auto dir = std::filesystem::temp_directory_path() / ("untangle_config_test_" + std::to_string(stamp));

        ASSERT_TRUE(std::filesystem::create_directory(dir));

        test_dir_ = dir;
        config_path_ = test_dir_ / "client_config.json";
    }

    void TearDown() override {
        if (!test_dir_.empty()) {
            std::error_code ec;
            std::filesystem::remove_all(test_dir_, ec);
        }
    }

    void expectDefaultConfig(const client::config::ClientConfig& config) {
        EXPECT_EQ(config.max_unlocked_level, 0u);
        EXPECT_EQ(config.window_width, 1280u);
        EXPECT_EQ(config.window_height, 720u);
        EXPECT_EQ(config.last_nickname, "Player");
        EXPECT_EQ(config.server_host, "127.0.0.1");
        EXPECT_EQ(config.locale, "ru");
        EXPECT_EQ(config.server_port, 8080u);
    }

    std::filesystem::path test_dir_;
    std::filesystem::path config_path_;
};

TEST_F(ClientConfigTest, CreatesDefaultConfigWhenFileIsMissing) {
    client::config::ClientConfigStorage storage(config_path_);

    EXPECT_FALSE(std::filesystem::exists(config_path_));

    auto config = storage.load();

    EXPECT_TRUE(std::filesystem::exists(config_path_));

    expectDefaultConfig(config);
}

TEST_F(ClientConfigTest, SaveAndLoadChangedConfig) {
    client::config::ClientConfigStorage storage(config_path_);

    auto config = storage.load();

    config.max_unlocked_level = 5;
    config.window_width = 1920;
    config.window_height = 1080;
    config.last_nickname = "TestPlayer";
    config.server_host = "localhost";
    config.locale = "en";
    config.server_port = 9000;

    ASSERT_TRUE(storage.save(config));

    auto loaded_config = storage.load();

    EXPECT_EQ(loaded_config.max_unlocked_level, 5u);
    EXPECT_EQ(loaded_config.window_width, 1920u);
    EXPECT_EQ(loaded_config.window_height, 1080u);
    EXPECT_EQ(loaded_config.last_nickname, "TestPlayer");
    EXPECT_EQ(loaded_config.server_host, "localhost");
    EXPECT_EQ(loaded_config.locale, "en");
    EXPECT_EQ(loaded_config.server_port, 9000u);
}

TEST_F(ClientConfigTest, RestoresDefaultsWhenJsonIsCorrupted) {
    client::config::ClientConfigStorage storage(config_path_);

    std::ofstream file(config_path_);
    file << "{ invalid json }";
    file.close();
    const auto config = storage.load();
    expectDefaultConfig(config);

    {
        std::ifstream restored_file(config_path_);
        nlohmann::json restored_json;
        ASSERT_NO_THROW(restored_file >> restored_json);
        EXPECT_EQ(restored_json.at("max_unlocked_level"), 0u);
        EXPECT_EQ(restored_json.at("window_width"), 1280u);
        EXPECT_EQ(restored_json.at("window_height"), 720u);
        EXPECT_EQ(restored_json.at("last_nickname"), "Player");
        EXPECT_EQ(restored_json.at("server_host"), "127.0.0.1");
        EXPECT_EQ(restored_json.at("locale"), "ru");
        EXPECT_EQ(restored_json.at("server_port"), 8080u);
    }
}
