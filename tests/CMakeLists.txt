# tests/CMakeLists.txt
add_executable(unit_tests test_cases.cpp)

# Link with GoogleTest and production code
target_link_libraries(unit_tests
    PRIVATE
    gtest_main
    metaprograming_toy_examples
)

# Register tests with CTest
include(GoogleTest)
gtest_discover_tests(unit_tests)