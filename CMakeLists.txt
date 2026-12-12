cmake_minimum_required(VERSION 3.16)
project(kursovaya_d3 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(circular_buffer INTERFACE)
target_include_directories(circular_buffer INTERFACE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

add_executable(demo src/main.cpp)
target_link_libraries(demo PRIVATE circular_buffer)

include(CTest)

if(BUILD_TESTING)
    include(FetchContent)

    FetchContent_Declare(
            googletest
            URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
    )
    FetchContent_MakeAvailable(googletest)

    add_executable(buffer_tests tests/test_circular_buffer.cpp)
    target_link_libraries(buffer_tests PRIVATE
            circular_buffer
            GTest::gtest_main
    )

    include(GoogleTest)
    gtest_discover_tests(buffer_tests)
endif()