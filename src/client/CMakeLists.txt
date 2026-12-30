# Библиотека логики клиента
# Сюда идёт всё, кроме main.cpp: контроллеры, сеть, сессии, UI.
add_library(untangle_client_lib STATIC
    app/app_controller.h
    app/app_controller.cpp
    config/client_config.h 
    input/input_controller.h 
    input/input_controller.cpp
    network/network_client.h 
    network/tcp_client.h 
    session/game_session.h 
    session/local_game_session.h
    session/remote_game_session.h
    ui/renderer.h 
    ui/sfml_renderer.h 
    ui/sfml_renderer.cpp
    ui/ui_action.h 
    ui/ui_manager.h
    ui/ui_manager.cpp
    ui/screens/lobby_screen.cpp
    ui/screens/game_hud.cpp
)

target_include_directories(untangle_client_lib PUBLIC ${PROJECT_SOURCE_DIR}/src)

target_link_libraries(untangle_client_lib PUBLIC
    project_warnings
    common_lib
    SFML::System
    SFML::Window
    SFML::Graphics
    ImGui-SFML::ImGui-SFML
)

# Исполняемый файл
add_executable(untangle_client
    main.cpp
)

target_link_libraries(untangle_client PRIVATE untangle_client_lib)

if(WIN32)
    target_link_libraries(untangle_client PUBLIC SFML::Main)
endif()

# Свойство применяется к исполняемому файлу.
set_target_properties(untangle_client PROPERTIES
    WIN32_EXECUTABLE $<IF:$<CONFIG:Release>,TRUE,FALSE>
)
