add_executable(untangle_tests
    common/test_math_primitives.cpp
    client_tests.cpp
    client/test_input.cpp
    server_tests.cpp
    common/test_logger.cpp
    common/geometry_tests.cpp
    client/sfml_renderer_tests.cpp
    ../src/client/ui/sfml_renderer.cpp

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

target_link_libraries(untangle_tests PRIVATE untangle_client_lib)
