# Integration test for version command
add_test(
    NAME test_version
    COMMAND ${CMAKE_BINARY_DIR}/netdesign --version
)

# Set test property to check output
set_tests_properties(test_version PROPERTIES
    PASS_REGULAR_EXPRESSION "\\[OK\\] version=0\\.1"
)
