#pragma once
#include <cstdint>
#include <filesystem>
#include <string>

namespace client::config {

namespace fs = std::filesystem;
struct ClientConfig {
    std::uint32_t max_unlocked_level = 0;
    std::uint32_t window_width = 1280;
    std::uint32_t window_height = 720;
    std::string last_nickname = "Player";
    std::string server_host = "127.0.0.1";
    std::string locale = "ru";
    std::uint16_t server_port = 8080;
};

class ClientConfigStorage {
public:
    explicit ClientConfigStorage(fs::path file_path) : file_path_(file_path) {}
    ClientConfig load() {
        return ClientConfig();
    }

    bool save(const ClientConfig& /*config*/) {
        return 0;
    }

private:
    fs::path file_path_;
};

}  // namespace client::config
