cmake_minimum_required(VERSION 3.16)
project(sis VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# libpqxx (PostgreSQL C++ client) is found with pkg-config
find_package(PkgConfig REQUIRED)
pkg_check_modules(PQXX REQUIRED IMPORTED_TARGET libpqxx)

# Core library: everything except main(), so the tests can use it too
add_library(sis_core STATIC
    src/validation.cpp
    src/cli.cpp
    src/logger.cpp
    src/database.cpp
)
target_include_directories(sis_core PUBLIC ${PROJECT_SOURCE_DIR}/include)
target_link_libraries(sis_core PUBLIC PkgConfig::PQXX)
target_compile_options(sis_core PRIVATE -Wall -Wextra -Wpedantic)

# The command line program
add_executable(sis src/main.cpp)
target_link_libraries(sis PRIVATE sis_core)
target_compile_options(sis PRIVATE -Wall -Wextra -Wpedantic)

# Tests (turned off in the Docker image build)
option(SIS_BUILD_TESTS "Build unit and integration tests" ON)
if(SIS_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()
