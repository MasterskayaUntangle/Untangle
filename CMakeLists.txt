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

# ln -s build/compile_commands.json .
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

set(THREADS_PREFER_PTHREAD_FLAG ON)
find_package(Threads REQUIRED)
find_package(Boost REQUIRED COMPONENTS
    asio
)
find_package(ImGui-SFML REQUIRED)
find_package(SFML REQUIRED)
find_package(nlohmann_json REQUIRED)
find_package(spdlog REQUIRED)
find_package(GTest REQUIRED)

# Header-only library; use STATIC + PUBLIC for target_* once .cpp sources exist
add_library(common_lib INTERFACE)
target_include_directories(common_lib INTERFACE ${CMAKE_SOURCE_DIR}/src/common)
target_compile_definitions(common_lib INTERFACE BOOST_BEAST_USE_STD_STRING_VIEW)
target_link_libraries(common_lib INTERFACE
    boost::boost
    nlohmann_json::nlohmann_json
    spdlog::spdlog gtest::gtest
)

# Here should be the actual *.cpp files
add_executable(untangle_client
    src/client/main.cpp # int main() { return 0; }
)
set_target_properties(untangle_client PROPERTIES
    WIN32_EXECUTABLE $<IF:$<CONFIG:Release>,TRUE,FALSE>
)
# Only concrete Boost components are linked. Boost::boost is header-only;
# its include directories are provided automatically by find_package.
target_link_libraries(untangle_client PRIVATE
    common_lib
    Threads::Threads
)

# Here should be the actual *.cpp files
add_executable(untangle_server
    src/server/main.cpp # int main() { return 0; }
)
target_link_libraries(untangle_server PRIVATE
    common_lib
    Threads::Threads
    ImGui-SFML::ImGui-SFML
    sfml::sfml
)

# Generate ctags (optional)
find_program(CTAGS ctags)
set(CTAGS_ARGS
    -R
    --c++-kinds=+p
    --fields=+iaS
    --extras=+q
    --exclude=build
    --exclude=static
)
if(CTAGS)
    add_custom_command(
        TARGET untangle_client POST_BUILD
        COMMAND ${CTAGS} ${CTAGS_ARGS} .
        WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
        COMMENT "Auto-generating ctags after build"
    )
    add_custom_target(tags
        COMMAND ${CTAGS} ${CTAGS_ARGS} .
        WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
        COMMENT "Manually generating ctags (make tags)"
    )
endif()
