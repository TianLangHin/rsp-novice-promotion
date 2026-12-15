# Prevent direct link warnings for fetching GTest
cmake_minimum_required(VERSION 3.24)

project(rsp VERSION 1.0 DESCRIPTION "Data Structures for RSP Novice Promotion")

# Setting the project to C++23 standard
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Fetch GTest
include(FetchContent)
FetchContent_Declare(
  GoogleTest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG v1.18.0
)
# Prevent overriding compiler/linker settings (Windows)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

# Header-only code implementations
file(GLOB_RECURSE DSA_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/dsa/*.hpp")
add_library(rsp_dsa INTERFACE)
target_include_directories(rsp_dsa INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/dsa")


# GTest tests start
enable_testing()

# GTest test files are in .cpp files instead
file(GLOB_RECURSE TEST_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/tests/*.cpp")

add_executable(rsp_tests ${TEST_SOURCES})
# Link the header-only code implementations to the testing suite as well
target_link_libraries(rsp_tests PRIVATE rsp_dsa GTest::gtest_main)


include(GoogleTest)
gtest_discover_tests(rsp_tests)
