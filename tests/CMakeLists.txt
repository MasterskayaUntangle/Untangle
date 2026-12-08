# ПОИСК ЗАГОЛОВКОВ
find_path(GTEST_INCLUDE_DIR gtest/gtest.h)
if(NOT GTEST_INCLUDE_DIR)
    message(FATAL_ERROR "КРИТИЧЕСКАЯ ОШИБКА: Не удалось найти gtest/gtest.h")
endif()

add_executable(untangle_tests
    common/test_math_primitives.cpp
    client_tests.cpp
    server_tests.cpp
    common/test_logger.cpp
)

target_include_directories(untangle_tests PRIVATE ${GTEST_INCLUDE_DIR})

target_link_libraries(untangle_tests PRIVATE
    project_warnings
    common_lib
    GTest::gtest
    GTest::gtest_main
    Threads::Threads
)

include(GoogleTest)
gtest_discover_tests(untangle_tests)
