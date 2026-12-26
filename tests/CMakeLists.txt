add_executable(untangle_tests
    common/test_math_primitives.cpp
    common/test_geometry.cpp
    client_tests.cpp
    server_tests.cpp
    ../src/common/math/geometry.cpp
)

target_link_libraries(untangle_tests PRIVATE
    project_warnings
    common_lib
    GTest::gtest_main
    Threads::Threads
)

include(GoogleTest)
gtest_discover_tests(untangle_tests)
