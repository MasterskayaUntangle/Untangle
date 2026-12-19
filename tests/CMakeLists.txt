add_executable(untangle_tests
    common_tests.cpp
    client_tests.cpp
    server_tests.cpp
    ../src/common/math/geometry.cpp
    ../src/common/game/graph.cpp
)

target_link_libraries(untangle_tests PRIVATE
    project_warnings
    common_lib
    GTest::gtest_main
    Threads::Threads
)

include(GoogleTest)
gtest_discover_tests(untangle_tests)
