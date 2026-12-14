cmake_minimum_required(VERSION 3.25)
project(LarianEntryProject VERSION 0.01 LANGUAGES C CXX)

# C++ standard set to C++20
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Leaving the option to build the game without graphics to perform tests faster
option(LEP_BUILD_APP    "Build the windowed game"   ON)
option(LEP_BUILD_TESTS  "Build the test suite"      ON)
option(LEP_SANITIZERS   "Enable ASan and UBSan"     OFF)

#include(cmake/CompilerWarnings.cmake)
#include(cmake/Sanitizers.cmake)
#include(cmake/Dependencies.cmake)

add_subdirectory(core)
add_subdirectory(sim)
if (LEP_BUILD_APP)
    add_subdirectory(app)
    add_subdirectory(tools)
endif()
if (LEP_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()

add_executable(LarianEntryProject app/src/main.cpp
        core/src/dummy.cpp
        sim/src/dummy.cpp)
