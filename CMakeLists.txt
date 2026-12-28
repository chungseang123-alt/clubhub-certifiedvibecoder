cmake_minimum_required(VERSION 3.28)
project(clubhub LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(clubhub_core
    src/club.cpp
    src/registration.cpp
    src/registration_rules.cpp
)
target_include_directories(clubhub_core PUBLIC include)

if(MSVC)
    target_compile_options(clubhub_core PRIVATE /W4)
else()
    target_compile_options(clubhub_core PRIVATE -Wall -Wextra -Wpedantic)
endif()

include(FetchContent)
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()
include(GoogleTest)

add_executable(registration_rules_test tests/registration_rules_test.cpp)
target_link_libraries(registration_rules_test PRIVATE clubhub_core GTest::gtest_main)

if(MSVC)
    target_compile_options(registration_rules_test PRIVATE /W4)
else()
    target_compile_options(registration_rules_test PRIVATE -Wall -Wextra -Wpedantic)
endif()

gtest_discover_tests(registration_rules_test)