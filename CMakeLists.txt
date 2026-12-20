cmake_minimum_required(VERSION 3.25)
project(DayOfWeekGUI CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(
        raylib
        URL https://github.com/raysan5/raylib/archive/refs/tags/5.5.tar.gz
)
FetchContent_MakeAvailable(raylib)

add_executable(DayOfWeekGUI main.cpp)
target_link_libraries(DayOfWeekGUI PRIVATE raylib)
if(WIN32)
    # Hides the console terminal window for Windows builds
    target_link_options(DayOfWeekGUI PRIVATE -mwindows)
endif()