add_executable(untangle_tests
    common/test_math_primitives.cpp
    client_tests.cpp
    client/test_input.cpp
    server_tests.cpp
    common/test_logger.cpp
    common/geometry_tests.cpp
    client/sfml_renderer_tests.cpp
    ${PROJECT_SOURCE_DIR}/src/client/ui/sfml_renderer.cpp
    ${PROJECT_SOURCE_DIR}/src/common/math/geometry.cpp
    ${PROJECT_SOURCE_DIR}/src/common/game/graph.cpp
    ${PROJECT_SOURCE_DIR}/src/common/game/level_generator.cpp
    ${PROJECT_SOURCE_DIR}/src/common/logging/logger.cpp    
    common/test_generator.cpp
)

target_link_libraries(untangle_tests PRIVATE
    project_warnings
    common_lib
    GTest::gtest_main
    Threads::Threads
    SFML::Graphics
    SFML::Window
    SFML::System
)

include(GoogleTest)
gtest_discover_tests(untangle_tests)

target_sources(untangle_tests PRIVATE ${PROJECT_SOURCE_DIR}/src/client/input/input_controller.cpp)
