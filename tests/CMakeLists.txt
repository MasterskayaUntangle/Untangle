add_executable(untangle_tests
    client/test_sfml_renderer.cpp
    common/test_geometry.cpp
    common/test_generator.cpp
    common/test_logger.cpp
    common/test_math_primitives.cpp
    common/test_graph.cpp
)

target_link_libraries(untangle_tests PRIVATE
    untangle_client_lib
    untangle_server_lib
    GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(untangle_tests)
