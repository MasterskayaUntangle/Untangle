add_executable(untangle_tests
    common_tests.cpp
    client_tests.cpp
    server_tests.cpp
    client/test_remote_session.cpp
)

target_link_libraries(untangle_tests PRIVATE
    project_warnings
    common_lib
    untangle_client_lib
    GTest::gtest_main
    Threads::Threads
)

include(GoogleTest)
gtest_discover_tests(untangle_tests)
