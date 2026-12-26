#pragma once
#include <cstdint>
#include <filesystem>
#include <string>
#include <utility>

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
    explicit ClientConfigStorage(std::filesystem::path file_path) noexcept : file_path_(std::move(file_path)) {}
    /**
     * @brief Загружает настройки клиента из JSON-файла.
     * @return Загруженные настройки или настройки по умолчанию,
     *         если файл отсутствует или повреждён.
     */
    [[nodiscard]] ClientConfig load() const;

    /**
     * @brief Сохраняет настройки клиента в JSON-файл.
     * @param config Настройки клиента для сохранения.
     * @return true при успешном сохранении, иначе false.
     */
    [[nodiscard]] bool save(const ClientConfig& config) const;

private:
    std::filesystem::path file_path_;
};

}  // namespace client::config
