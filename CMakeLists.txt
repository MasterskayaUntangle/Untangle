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
    target_compile_options(project_warnings INTERFACE /W4 /WX /utf-8)
else()
    target_compile_options(project_warnings INTERFACE
        -Wall -Wextra -Wpedantic -Werror
    )
endif()

# Header-only library; use STATIC + PUBLIC for target_* once .cpp sources exist
add_library(common_lib INTERFACE)
target_include_directories(common_lib INTERFACE ${CMAKE_SOURCE_DIR}/src)
target_link_libraries(common_lib INTERFACE
    Boost::headers  # asio (header-only)
    Threads::Threads
    nlohmann_json::nlohmann_json
    spdlog::spdlog
)

add_executable(untangle_client
    src/client/app/app_controller.cpp
    src/client/input/input_controller.cpp
    src/client/main.cpp
    src/common/game/graph.cpp
    src/common/math/geometry.cpp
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

# Tests
enable_testing()
add_subdirectory(tests)

# Generate project-wide ctags (optional)
find_program(CTAGS ctags)
if(CTAGS)
set(CTAGS_ARGS
    -R
    --c++-kinds=+p                  # add function prototypes
    --fields=+iaS                   # add inheritance, access, signature
    --extras=+q                     # add fully qualified names
    --exclude=${CMAKE_BINARY_DIR}   # skip build dir
    --exclude=static                # skip third-party code
    )
    # Manual: cmake --build build --parallel --target tags (or make tags).
    # To regenerate tags on every build, add ALL: add_custom_target(tags ALL ...)
    add_custom_target(tags
        COMMAND ${CTAGS} ${CTAGS_ARGS} ${PROJECT_SOURCE_DIR}
        # ctags writes `tags` to cwd and resolves relative --exclude paths from it
        WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}
        COMMENT "Generating ctags for the whole project"
        VERBATIM
    )
endif()
