add_executable(untangle_tests
<<<<<<< HEAD
    common/test_math_primitives.cpp
=======
>>>>>>> e8a4a15 (fix: review comments)
    client_tests.cpp
    server_tests.cpp
    common/test_logger.cpp
)

target_link_libraries(untangle_tests PRIVATE
<<<<<<< HEAD
    project_warnings
=======
>>>>>>> e8a4a15 (fix: review comments)
    common_lib
    GTest::gtest_main
    Threads::Threads
)

include(GoogleTest)
gtest_discover_tests(untangle_tests)
