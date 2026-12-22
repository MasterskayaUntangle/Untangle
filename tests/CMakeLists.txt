add_executable(untangle_tests
    common/test_math_primitives.cpp
    client_tests.cpp
    server_tests.cpp
    common/test_logger.cpp
    client/test_tcp_client.cpp
)

target_link_libraries(untangle_tests PRIVATE
    project_warnings
    common_lib
    GTest::gtest_main
    Threads::Threads
    untangle_client_lib
)

include(GoogleTest)
gtest_discover_tests(untangle_tests)
