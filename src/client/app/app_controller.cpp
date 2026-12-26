#include "app_controller.h"


void client::app_ui::AppController::run()
{

}

void client::app_ui::AppController::handleUiAction(const UiAction& action)
{
    if (const auto* startAction = std::get_if<StartLocalAction>(&action)) {
        const std::uint32_t lvl = startAction->level_index;

        if (lvl == StartLocalAction::NoLevelIndex){
            // начинаем с первого уровня
        } else {
            // начинаем с конкретного уровня (lvl)
        }

    } else if (std::get_if<ExitToMenuAction>(&action)) {
        window_.close();
    }
}

void client::app_ui::AppController::processNetworkPackets()
{

}

