add_executable(untangle_tests
    common_tests.cpp
    client_tests.cpp
    server_tests.cpp
    test_client_config.cpp
)

target_link_libraries(untangle_tests PRIVATE
    project_warnings
    common_lib
    GTest::gtest_main
    Threads::Threads
    client_config_lib
)

include(GoogleTest)
gtest_discover_tests(untangle_tests)
