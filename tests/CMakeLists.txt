add_executable(untangle_tests
    common/test_math_primitives.cpp
    client_tests.cpp
    server_tests.cpp
    common/test_logger.cpp
    common/geometry_tests.cpp
    client/sfml_renderer_tests.cpp
    ../src/client/ui/sfml_renderer.cpp

    test_client_config.cpp
)

target_link_libraries(untangle_tests PRIVATE
    project_warnings
    common_lib
    GTest::gtest_main
    Threads::Threads
    SFML::Graphics
    SFML::Window
    SFML::System
    
    untangle_client_lib
)

include(GoogleTest)
gtest_discover_tests(untangle_tests)
