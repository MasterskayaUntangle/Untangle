# Библиотека логики сервера
# Сюда будет уходить всё, кроме main.cpp: сеть, сессии, игровая логика.
add_library(untangle_server_lib STATIC
   tcp_server.cpp
   tcp_server.h
)

target_include_directories(untangle_server_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

# Общие предупреждения и common_lib.
# PUBLIC: чтобы тесты могли линковаться с untangle_server_lib
# и автоматически получать include-путь src/ и зависимости.
target_link_libraries(untangle_server_lib PUBLIC
    project_warnings
    common_lib
)

# Исполняемый файл
add_executable(untangle_server
    main.cpp
)

target_link_libraries(untangle_server PRIVATE untangle_server_lib)
