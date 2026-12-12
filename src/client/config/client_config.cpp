#include "client_config.h"
#include "common/logging/logger.h"

#include <nlohmann/json.hpp>
#include <fstream>

namespace client::config {

// save() - Сохраняет настройки в файл конфигурации. Возвращает true, если сохранение прошло успешно, иначе false.
bool ClientConfigStorage::save(const ClientConfig& config) {

    nlohmann::json j;

    j["max_unlocked_level"] = config.max_unlocked_level;
    j["window_width"] = config.window_width;
    j["window_height"] = config.window_height;
    j["last_nickname"] = config.last_nickname;
    j["server_host"] = config.server_host;
    j["locale"] = config.locale;
    j["server_port"] = config.server_port;

    std::ofstream file_(file_path_);

    if (!file_) {
        LOG_ERROR("Failed to open config file for writing: {}", file_path_.string());
        return false;
    }

    file_ << j.dump(4);

    file_.close();

    if (!file_) {

        LOG_ERROR("Failed to write config file: {}", file_path_.string());
        return false;
    }

    LOG_INFO("Configuration saved to {}", file_path_.string());
    return true;
}

// load() - Читает настройки из файла конфигурации. Если файл не существует или не может быть прочитан, возвращает
// настройки по умолчанию.
ClientConfig ClientConfigStorage::load() {
    ClientConfig config;
    std::ifstream file_(file_path_);
    if (!file_) {
        LOG_WARN("Config file not found: {}. Using default configuration.", file_path_.string());

        save(config);

        return config;
    }
    try {
        nlohmann::json j;

        file_ >> j;

        j.at("max_unlocked_level").get_to(config.max_unlocked_level);
        j.at("window_width").get_to(config.window_width);
        j.at("window_height").get_to(config.window_height);
        j.at("last_nickname").get_to(config.last_nickname);
        j.at("server_host").get_to(config.server_host);
        j.at("locale").get_to(config.locale);
        j.at("server_port").get_to(config.server_port);
    }

        catch (const nlohmann::json::exception& error) {
            LOG_WARN("Failed to parse config file: {}. Using default configuration. Error: {}",
                file_path_.string(),
                error.what());

        file_.close();

        config = ClientConfig{};

        save(config);
        }

    return config;
}

}  // namespace client::config