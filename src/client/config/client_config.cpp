#include "client_config.h"
#include "common/logging/logger.h"

#include <nlohmann/json.hpp>
#include <fstream>
#include <system_error>
#include <stdexcept>

namespace fs = std::filesystem;

namespace client::config {

// save() - Сохраняет настройки в файл конфигурации. Возвращает true, если сохранение прошло успешно, иначе false.
bool ClientConfigStorage::save(const ClientConfig& config) {

    if (file_path_.has_parent_path()) {
        std::error_code ec;
        fs::create_directories(file_path_.parent_path(), ec);

        if (ec) {
        
        LOG_ERROR("Failed to create config directorty: {}", ec.message());
            return false;
        }
    }

    nlohmann::json j;

    j["max_unlocked_level"] = config.max_unlocked_level;
    j["window_width"] = config.window_width;
    j["window_height"] = config.window_height;
    j["last_nickname"] = config.last_nickname;
    j["server_host"] = config.server_host;
    j["locale"] = config.locale;
    j["server_port"] = config.server_port;

    std::string data;

    try {
        data = j.dump(4);
    } catch (const nlohmann::json::exception& error) {
        LOG_ERROR("Failed to serialize config to JSON: {}", error.what());
        return false;
    }

    auto temp_path = file_path_;
    temp_path += ".tmp";

    std::ofstream file_(temp_path);

    if (!file_) {
        LOG_ERROR("Failed to open config file for writing: {}", temp_path.string());
        return false;
    }

    file_ << data;
    file_.flush();

    if (file_.fail()) {
        LOG_ERROR("Failed to write config file: {}", temp_path.string());
        file_.close();
        std::error_code ec;
        fs::remove(temp_path, ec);
        return false;
    }

    file_.close();

    if (file_.fail()) {
        LOG_ERROR("Failed to close config file: {}", temp_path.string());
        std::error_code ec;
        fs::remove(temp_path, ec);
        return false;
    }

    std::error_code ec;
    fs::rename(temp_path, file_path_, ec);

    if (ec) {
        LOG_ERROR("Failed to replace config file: {}", ec.message());
        fs::remove(temp_path, ec);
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
        std::error_code ec;

        if (!fs::exists(file_path_, ec) && !ec) {
            LOG_WARN("Config file not found: {}. Using default configuration.", file_path_.string());

            if (!save(config)) {
                LOG_ERROR("Failed to save default configuration: {}", file_path_.string());
            }
        } else {
            LOG_WARN("Failed to open config file: {}", file_path_.string());
        }

        return config;
    }

       try {
        nlohmann::json j;

        file_ >> j;

        if (!j.is_object()) {
            throw std::runtime_error("Config must be a JSON object");
        }

        config.max_unlocked_level = j.value("max_unlocked_level", config.max_unlocked_level);
        config.window_width = j.value("window_width", config.window_width);
        config.window_height = j.value("window_height", config.window_height);
        config.last_nickname = j.value("last_nickname", config.last_nickname);
        config.server_host = j.value("server_host", config.server_host);
        config.locale = j.value("locale", config.locale);
        config.server_port = j.value("server_port", config.server_port);
    }

        catch (const std::exception& error) {
            LOG_WARN("Failed to parse config file: {}. Using default configuration. Error: {}",
                file_path_.string(),
                error.what());

        file_.close();

        config = ClientConfig{};

        if (!save(config)) {
            LOG_ERROR("Failed to save default configuration: {}", file_path_.string());
        }   
        }

    return config;
}

}  // namespace client::config