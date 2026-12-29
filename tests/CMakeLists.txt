add_executable(untangle_tests
    common/test_math_primitives.cpp
    common/test_logger.cpp
    common/test_frame_codec.cpp
    common/test_generator.cpp
    common/geometry_tests.cpp
    client/sfml_renderer_tests.cpp
    # сюда же остальные тесты по мере переноса из common_tests.cpp
)

target_link_libraries(untangle_tests PRIVATE
    untangle_client_lib
    untangle_server_lib
    GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(untangle_tests)