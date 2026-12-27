add_executable(untangle_client client/main.cpp)
add_executable(untangle_server server/main.cpp)

foreach(target IN ITEMS untangle_client untangle_server)
    target_include_directories(${target} PRIVATE "${PROJECT_SOURCE_DIR}/src")
    target_link_libraries(${target} PRIVATE spdlog::spdlog)
endforeach()
