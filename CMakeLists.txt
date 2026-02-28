cmake_minimum_required(VERSION 3.10)
project(DataStructureProject)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Main executable
add_executable(netdesign src/main.cpp)

# Enable testing
enable_testing()

# Add tests
add_subdirectory(tests)
