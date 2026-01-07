cmake_minimum_required(VERSION 3.10)
project(SearchEngine)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Include directories
include_directories(include)

# Source files
set(SOURCES
    src/main.cpp
)

# Executable
add_executable(search_engine ${SOURCES})

# Compiler flags
if(MSVC)
    target_compile_options(search_engine PRIVATE /W4)
else()
    target_compile_options(search_engine PRIVATE -Wall -Wextra -pthread)
endif()