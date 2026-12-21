cmake_minimum_required(VERSION 3.20)
project(timetools)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


add_subdirectory(src)


option(ENABLE_TEST_BUILDS "Enabling tests builds." OFF)

if (ENABLE_TEST_BUILDS)
    enable_testing()
    add_subdirectory(tests)
endif()
