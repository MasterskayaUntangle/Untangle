#include "client/config/client_config.h"
#include <gtest/gtest.h>

#include <filesystem>
#include <chrono>
#include <string>
#include <fstream>
#include <nlohmann/json.hpp>

TEST(ClientConfigTests, CreatesDefaultConfigWhenFileIsMissing) {
    const auto temp_dir = std::filesystem::temp_directory_path();
    const auto stamp = std::chrono::steady_clock::now().time_since_epoch().count();
    const auto test_dir = temp_dir / ("untangle_config_sets_" + std::to_string(stamp));

    std::filesystem::create_directory(test_dir);

    const auto config_path = test_dir / "client_config.json";

    client::config::ClientConfigStorage storage(config_path);

    EXPECT_FALSE(std::filesystem::exists(config_path));

    auto config = storage.load();

    EXPECT_TRUE(std::filesystem::exists(config_path));

    EXPECT_EQ(config.max_unlocked_level, 0u);
    EXPECT_EQ(config.window_width, 1280u);
    EXPECT_EQ(config.window_height, 720u);
    EXPECT_EQ(config.last_nickname, "Player");
    EXPECT_EQ(config.server_host, "127.0.0.1");
    EXPECT_EQ(config.locale, "ru");
    EXPECT_EQ(config.server_port, 8080u);

    std::filesystem::remove_all(test_dir);
}

TEST(ClientConfigTests, SaveAndLoadChangedConfig) {
    const auto temp_dir = std::filesystem::temp_directory_path();
    const auto stamp = std::chrono::steady_clock::now().time_since_epoch().count();
    const auto test_dir = temp_dir / ("untangle_config_sets_" + std::to_string(stamp));

    std::filesystem::create_directory(test_dir);

    const auto config_path = test_dir / "client_config.json";

    client::config::ClientConfigStorage storage(config_path);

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

    std::filesystem::remove_all(test_dir);
}

TEST(ClientConfigTests, RestoresDefaultsWhenJsonIsCorrupted) {
    const auto temp_dir = std::filesystem::temp_directory_path();
    const auto stamp = std::chrono::steady_clock::now().time_since_epoch().count();
    const auto test_dir = temp_dir / ("untangle_config_sets_" + std::to_string(stamp));

    std::filesystem::create_directory(test_dir);

    const auto config_path = test_dir / "client_config.json";

    client::config::ClientConfigStorage storage(config_path);

    std::ofstream file(config_path);
    file << "{ invalid json }";
    file.close();
    const auto config = storage.load();
    EXPECT_EQ(config.max_unlocked_level, 0u);
    EXPECT_EQ(config.window_width, 1280u);
    EXPECT_EQ(config.window_height, 720u);
    EXPECT_EQ(config.last_nickname, "Player");
    EXPECT_EQ(config.server_host, "127.0.0.1");
    EXPECT_EQ(config.locale, "ru");
    EXPECT_EQ(config.server_port, 8080u);


    {
        std::ifstream restored_file(config_path);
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

        std::filesystem::remove_all(test_dir);
}
