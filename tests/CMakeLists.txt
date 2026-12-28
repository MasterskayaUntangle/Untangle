add_executable(untangle_tests
    common/test_math_primitives.cpp
    client_tests.cpp
    server_tests.cpp
    common/test_logger.cpp
    common/geometry_tests.cpp
    client/sfml_renderer_tests.cpp
    common/test_generator.cpp
    client/test_local_game_session.cpp
    ${PROJECT_SOURCE_DIR}/src/client/ui/sfml_renderer.cpp
    ${PROJECT_SOURCE_DIR}/src/common/math/geometry.cpp
    ${PROJECT_SOURCE_DIR}/src/common/game/graph.cpp
    ${PROJECT_SOURCE_DIR}/src/common/game/level_generator.cpp
    ${PROJECT_SOURCE_DIR}/src/common/logging/logger.cpp
    ${PROJECT_SOURCE_DIR}/src/client/session/local_game_session.cpp
    ${PROJECT_SOURCE_DIR}/src/common/game/untangle_engine.cpp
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
