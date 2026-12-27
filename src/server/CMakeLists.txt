# Библиотека логики сервера
# Сюда будет уходить всё, кроме main.cpp: сеть, сессии, игровая логика.
add_library(untangle_server_lib STATIC
   tcp_server.cpp
   tcp_session.cpp
   tcp_server.h
   tcp_session.h
)

target_include_directories(untangle_server_lib PUBLIC ${PROJECT_SOURCE_DIR}/src)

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
