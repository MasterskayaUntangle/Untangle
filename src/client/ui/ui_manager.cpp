#include "client/ui/ui_manager.h"

namespace client::app_ui {

UiAction UiManager::renderMainMenu(config::ClientConfig& /*config*/) {
    return NoAction{};
}

UiAction UiManager::renderLevelSelect(std::uint32_t /*max_level*/) {
    return NoAction{};
}

}  // namespace client::app_ui
