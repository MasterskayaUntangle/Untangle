namespace client::config {
struct ClientConfig {
    std::uint32_t max_unlocked_level = 0;
    std::uint32_t window_width = 1280;
    std::uint32_t window_height = 720;
    std::string last_nickname = "Player";
    std::string server_host = "127.0.0.1";
    std::string locale = "ru";
    std::uint16_t server_port = 8080;
};
}
