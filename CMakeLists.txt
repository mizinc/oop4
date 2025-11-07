cmake_minimum_required(VERSION 3.16)
project(FiguresProject)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(SOURCE_FILES
    src/Point.h
    src/Figure.h
    src/Square.h
    src/Rectangle.h
    src/Trapezoid.h
    src/Rhombus.h
    src/Array.h
    src/main.cpp
)

add_executable(Figures ${SOURCE_FILES})

target_include_directories(Figures PRIVATE src)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(Figures PRIVATE -Wall -Wextra)
endif()

include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/03597a01ee50ed33e9fdab5985c4c8f0c430d8cb.zip
)

set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

set(TEST_SOURCES
    tests/FiguresTest.cpp
)

add_executable(FiguresTest ${TEST_SOURCES})

target_include_directories(FiguresTest PRIVATE src)

target_link_libraries(FiguresTest GTest::gtest GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(FiguresTest)