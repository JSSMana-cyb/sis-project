# Unit tests: no database needed
add_executable(unit_tests unit_tests.cpp)
target_link_libraries(unit_tests PRIVATE sis_core)
add_test(NAME unit_tests COMMAND unit_tests)

# Integration tests: need a running PostgreSQL (DB_* environment variables).
# They exit with 77 when DB_HOST is not set, which CTest reports as "skipped".
add_executable(integration_tests integration_tests.cpp)
target_link_libraries(integration_tests PRIVATE sis_core)
add_test(NAME integration_tests COMMAND integration_tests)
set_tests_properties(integration_tests PROPERTIES SKIP_RETURN_CODE 77)
