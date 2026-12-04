# Requires 'conanfile.txt' or 'conanfile.py' in the project root.
# Note: C++20 is set for both Conan (ABI-compatible libs)
# and CMake (compilation). Consistency is required for linking.
# Env Setup (example for legacy/stable Python):
#   pyenv install 3.12 && pyenv local 3.12
#   python3.12 -m venv .venv && source .venv/bin/activate
#   pip install --upgrade pip
#   pip install conan
# Chain: Conan install -> CMake configure -> CMake build
# conan profile detect
# conan install . --build=missing --output-folder=build -s build_type=Debug -s compiler.cppstd=20 -s compiler.libcxx=libstdc++11
# cmake -S . -B build -DCMAKE_TOOLCHAIN_FILE=build/conan_toolchain.cmake -DCMAKE_BUILD_TYPE=Debug
# cmake --build build --parallel

cmake_minimum_required(VERSION 3.20)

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

set(THREADS_PREFER_PTHREAD_FLAG ON)
find_package(Threads REQUIRED)
find_package(Boost REQUIRED COMPONENTS asio)
find_package(SFML 3 REQUIRED COMPONENTS Graphics Window System)
if(WIN32)
    find_package(SFML 3 REQUIRED COMPONENTS Main)
endif()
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
    Boost::headers  # asio (header-only)
    Threads::Threads
    nlohmann_json::nlohmann_json
    spdlog::spdlog
)

add_executable(untangle_client
    src/client/app/app_controller.cpp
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
# Skip ctags generation on CI to avoid failures with older pre-installed versions
if(CTAGS AND NOT DEFINED ENV{CI})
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
