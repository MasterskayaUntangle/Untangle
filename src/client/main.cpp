#include "../src/common/logging/logger.h"
#include "../src/client/app/app_controller.h"


int main() {

#ifndef NDEBUG
    common::logging::Logger::init("app-controller",
                                  "appControllerLogs.txt",
                                  common::logging::LogLevel::Debug,
                                  0, 0);
#else
    common::logging::Logger::init("app-controller",
                                  "appControllerLogs.txt",
                                  common::logging::LogLevel::Warn,
                                  0, 0);
#endif

    client::app_ui::AppController::run();
    return 0;
}
