# Integration test for version command
add_test(
    NAME test_version
    COMMAND ${CMAKE_BINARY_DIR}/netdesign --version
)

set_tests_properties(test_version PROPERTIES
    PASS_REGULAR_EXPRESSION "\\[OK\\] version=0\\.1"
)

# Unit test for graph module
add_executable(test_graph test_graph.cpp ${CMAKE_SOURCE_DIR}/src/graph.cpp)
target_include_directories(test_graph PRIVATE ${CMAKE_SOURCE_DIR}/include)

add_test(
    NAME test_graph
    COMMAND test_graph
    WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
)

set_tests_properties(test_graph PROPERTIES
    PASS_REGULAR_EXPRESSION "\\[OK\\] all tests passed"
)

# Unit test for graph CRUD operations
add_executable(test_graph_crud test_graph_crud.cpp ${CMAKE_SOURCE_DIR}/src/graph.cpp)
target_include_directories(test_graph_crud PRIVATE ${CMAKE_SOURCE_DIR}/include)

add_test(
    NAME test_graph_crud
    COMMAND test_graph_crud
    WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
)

set_tests_properties(test_graph_crud PROPERTIES
    PASS_REGULAR_EXPRESSION "\\[OK\\] all tests passed"
)

# Unit test for storage module
add_executable(test_storage test_storage.cpp ${CMAKE_SOURCE_DIR}/src/storage.cpp)
target_include_directories(test_storage PRIVATE ${CMAKE_SOURCE_DIR}/include)

add_test(
    NAME test_storage
    COMMAND test_storage
    WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
)

set_tests_properties(test_storage PROPERTIES
    PASS_REGULAR_EXPRESSION "\\[OK\\] all tests passed"
)

# Unit test for graph connectivity
add_executable(test_connectivity test_connectivity.cpp ${CMAKE_SOURCE_DIR}/src/graph.cpp)
target_include_directories(test_connectivity PRIVATE ${CMAKE_SOURCE_DIR}/include)

add_test(
    NAME test_connectivity
    COMMAND test_connectivity
    WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
)

set_tests_properties(test_connectivity PROPERTIES
    PASS_REGULAR_EXPRESSION "\\[OK\\] all tests passed"
)

# Unit test for minimum edge connection
add_executable(test_min_connect test_min_connect.cpp ${CMAKE_SOURCE_DIR}/src/graph.cpp)
target_include_directories(test_min_connect PRIVATE ${CMAKE_SOURCE_DIR}/include)

add_test(
    NAME test_min_connect
    COMMAND test_min_connect
    WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
)

set_tests_properties(test_min_connect PROPERTIES
    PASS_REGULAR_EXPRESSION "\\[OK\\] all tests passed"
)

# Unit test for Dijkstra shortest path
add_executable(test_dijkstra test_dijkstra.cpp ${CMAKE_SOURCE_DIR}/src/graph.cpp)
target_include_directories(test_dijkstra PRIVATE ${CMAKE_SOURCE_DIR}/include)

add_test(
    NAME test_dijkstra
    COMMAND test_dijkstra
    WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
)

set_tests_properties(test_dijkstra PROPERTIES
    PASS_REGULAR_EXPRESSION "\\[OK\\] all tests passed"
)

# Unit test for tour (greedy traversal)
add_executable(test_tour test_tour.cpp ${CMAKE_SOURCE_DIR}/src/graph.cpp)
target_include_directories(test_tour PRIVATE ${CMAKE_SOURCE_DIR}/include)

add_test(
    NAME test_tour
    COMMAND test_tour
    WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
)

set_tests_properties(test_tour PROPERTIES
    PASS_REGULAR_EXPRESSION "\\[OK\\] all tests passed"
)

# Unit test for MST (minimum spanning tree)
add_executable(test_mst test_mst.cpp ${CMAKE_SOURCE_DIR}/src/graph.cpp)
target_include_directories(test_mst PRIVATE ${CMAKE_SOURCE_DIR}/include)

add_test(
    NAME test_mst
    COMMAND test_mst
    WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
)

set_tests_properties(test_mst PROPERTIES
    PASS_REGULAR_EXPRESSION "\\[OK\\] all tests passed"
)

# Unit test for data generation
add_executable(test_data_gen test_data_gen.cpp ${CMAKE_SOURCE_DIR}/src/graph.cpp ${CMAKE_SOURCE_DIR}/src/storage.cpp)
target_include_directories(test_data_gen PRIVATE ${CMAKE_SOURCE_DIR}/include)

add_test(
    NAME test_data_gen
    COMMAND test_data_gen
    WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
)

set_tests_properties(test_data_gen PROPERTIES
    PASS_REGULAR_EXPRESSION "\\[OK\\] all tests passed"
)

