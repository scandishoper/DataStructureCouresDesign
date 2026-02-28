cmake_minimum_required(VERSION 3.10)
project(DataStructureProject)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Include directories
include_directories(${CMAKE_SOURCE_DIR}/include)

# Source files
set(CORE_SOURCES src/graph.cpp src/storage.cpp)

# Main executable
add_executable(netdesign src/main.cpp ${CORE_SOURCES})

# Enable testing
enable_testing()

# Add tests
add_subdirectory(tests)
