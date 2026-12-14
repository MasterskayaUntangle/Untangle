cmake_minimum_required(VERSION 3.30)

project(untangle CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Emits compile_commands.json for clangd/clang-tidy.
# Only supported by Makefile and Ninja generators;
# silently ignored by the Visual Studio generator.
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# Dependencies
set(THREADS_PREFER_PTHREAD_FLAG ON)
find_package(Threads REQUIRED)
find_package(Boost REQUIRED)
find_package(SFML 3 REQUIRED COMPONENTS Graphics Window System)
if(WIN32)
    find_package(SFML 3 REQUIRED COMPONENTS Main)
endif()
find_package(OpenGL REQUIRED)
find_package(ImGui-SFML REQUIRED)
find_package(nlohmann_json REQUIRED)
find_package(spdlog REQUIRED)
find_package(GTest REQUIRED)

# Project-wide compiler warnings
add_library(project_warnings INTERFACE)
if(MSVC)
    target_compile_options(project_warnings INTERFACE /W4 /WX)
else()
    target_compile_options(project_warnings INTERFACE
        -Wall -Wextra -Wpedantic -Werror
    )
endif()

# Header-only library; use STATIC + PUBLIC for target_* once .cpp sources exist
add_library(common_lib INTERFACE)
target_include_directories(common_lib INTERFACE ${CMAKE_SOURCE_DIR}/src)
target_link_libraries(common_lib INTERFACE
add_library(common_lib STATIC
    src/common/logging/logger.cpp
)
target_include_directories(common_lib PUBLIC ${CMAKE_SOURCE_DIR}/src)
target_link_libraries(common_lib PUBLIC
    Boost::headers  # asio (header-only)
    Threads::Threads
    nlohmann_json::nlohmann_json
    spdlog::spdlog
)
target_link_libraries(common_lib PRIVATE project_warnings)

add_executable(untangle_client
    src/client/main.cpp
)
set_target_properties(untangle_client PROPERTIES
    WIN32_EXECUTABLE $<IF:$<CONFIG:Release>,TRUE,FALSE>
)
target_link_libraries(untangle_client PRIVATE
    project_warnings
    common_lib
    SFML::System
    SFML::Window
    SFML::Graphics
    ImGui-SFML::ImGui-SFML
)
if(WIN32)
    target_link_libraries(untangle_client PRIVATE SFML::Main)
endif()

add_executable(untangle_server
    src/server/main.cpp
)
target_link_libraries(untangle_server PRIVATE
    project_warnings
    common_lib
)
# Subprojects
add_subdirectory(src/common)
add_subdirectory(src/client)
add_subdirectory(src/server)

# Tests
enable_testing()
add_subdirectory(tests)

# Generate ctags (optional)
find_program(CTAGS ctags)
set(CTAGS_ARGS
    -R
    --c++-kinds=+p      # add function prototypes
    --fields=+iaS       # add inheritance, access, signature
    --extras=+q         # add fully qualified names
    --exclude=build     # skip generated files
    --exclude=static    # skip third-party code
)
if(CTAGS)
    add_custom_command(
        TARGET untangle_client POST_BUILD
        COMMAND ${CTAGS} ${CTAGS_ARGS} .
        WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
        COMMENT "Auto-generating ctags after build"
        VERBATIM
    )
    add_custom_target(tags
        COMMAND ${CTAGS} ${CTAGS_ARGS} .
        WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
        COMMENT "Manually generating ctags (make tags)"
        VERBATIM
    )
endif()
