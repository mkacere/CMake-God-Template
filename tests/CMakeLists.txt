add_executable(myproject_tests
    test_core.cpp
)

target_link_libraries(myproject_tests
    PRIVATE
        MyProject::All
        project_warnings
        project_sanitizers
        GTest::gtest_main
        GTest::gmock
)

include(GoogleTest)
gtest_discover_tests(myproject_tests)
