# CMake generated Testfile for 
# Source directory: /home/scandi/DataStructureCouresDesign/tests
# Build directory: /home/scandi/DataStructureCouresDesign/build/tests
# 
# This file includes the relevant testing commands required for 
# testing this directory and lists subdirectories to be tested as well.
add_test(test_version "/home/scandi/DataStructureCouresDesign/build/netdesign" "--version")
set_tests_properties(test_version PROPERTIES  PASS_REGULAR_EXPRESSION "\\[OK\\] version=0\\.1" _BACKTRACE_TRIPLES "/home/scandi/DataStructureCouresDesign/tests/CMakeLists.txt;2;add_test;/home/scandi/DataStructureCouresDesign/tests/CMakeLists.txt;0;")
add_test(test_graph "/home/scandi/DataStructureCouresDesign/build/tests/test_graph")
set_tests_properties(test_graph PROPERTIES  PASS_REGULAR_EXPRESSION "\\[OK\\] all tests passed" WORKING_DIRECTORY "/home/scandi/DataStructureCouresDesign" _BACKTRACE_TRIPLES "/home/scandi/DataStructureCouresDesign/tests/CMakeLists.txt;15;add_test;/home/scandi/DataStructureCouresDesign/tests/CMakeLists.txt;0;")
add_test(test_graph_crud "/home/scandi/DataStructureCouresDesign/build/tests/test_graph_crud")
set_tests_properties(test_graph_crud PROPERTIES  PASS_REGULAR_EXPRESSION "\\[OK\\] all tests passed" WORKING_DIRECTORY "/home/scandi/DataStructureCouresDesign" _BACKTRACE_TRIPLES "/home/scandi/DataStructureCouresDesign/tests/CMakeLists.txt;29;add_test;/home/scandi/DataStructureCouresDesign/tests/CMakeLists.txt;0;")
add_test(test_storage "/home/scandi/DataStructureCouresDesign/build/tests/test_storage")
set_tests_properties(test_storage PROPERTIES  PASS_REGULAR_EXPRESSION "\\[OK\\] all tests passed" WORKING_DIRECTORY "/home/scandi/DataStructureCouresDesign" _BACKTRACE_TRIPLES "/home/scandi/DataStructureCouresDesign/tests/CMakeLists.txt;43;add_test;/home/scandi/DataStructureCouresDesign/tests/CMakeLists.txt;0;")
add_test(test_connectivity "/home/scandi/DataStructureCouresDesign/build/tests/test_connectivity")
set_tests_properties(test_connectivity PROPERTIES  PASS_REGULAR_EXPRESSION "\\[OK\\] all tests passed" WORKING_DIRECTORY "/home/scandi/DataStructureCouresDesign" _BACKTRACE_TRIPLES "/home/scandi/DataStructureCouresDesign/tests/CMakeLists.txt;57;add_test;/home/scandi/DataStructureCouresDesign/tests/CMakeLists.txt;0;")
add_test(test_min_connect "/home/scandi/DataStructureCouresDesign/build/tests/test_min_connect")
set_tests_properties(test_min_connect PROPERTIES  PASS_REGULAR_EXPRESSION "\\[OK\\] all tests passed" WORKING_DIRECTORY "/home/scandi/DataStructureCouresDesign" _BACKTRACE_TRIPLES "/home/scandi/DataStructureCouresDesign/tests/CMakeLists.txt;71;add_test;/home/scandi/DataStructureCouresDesign/tests/CMakeLists.txt;0;")
add_test(test_dijkstra "/home/scandi/DataStructureCouresDesign/build/tests/test_dijkstra")
set_tests_properties(test_dijkstra PROPERTIES  PASS_REGULAR_EXPRESSION "\\[OK\\] all tests passed" WORKING_DIRECTORY "/home/scandi/DataStructureCouresDesign" _BACKTRACE_TRIPLES "/home/scandi/DataStructureCouresDesign/tests/CMakeLists.txt;85;add_test;/home/scandi/DataStructureCouresDesign/tests/CMakeLists.txt;0;")
add_test(test_tour "/home/scandi/DataStructureCouresDesign/build/tests/test_tour")
set_tests_properties(test_tour PROPERTIES  PASS_REGULAR_EXPRESSION "\\[OK\\] all tests passed" WORKING_DIRECTORY "/home/scandi/DataStructureCouresDesign" _BACKTRACE_TRIPLES "/home/scandi/DataStructureCouresDesign/tests/CMakeLists.txt;99;add_test;/home/scandi/DataStructureCouresDesign/tests/CMakeLists.txt;0;")
add_test(test_mst "/home/scandi/DataStructureCouresDesign/build/tests/test_mst")
set_tests_properties(test_mst PROPERTIES  PASS_REGULAR_EXPRESSION "\\[OK\\] all tests passed" WORKING_DIRECTORY "/home/scandi/DataStructureCouresDesign" _BACKTRACE_TRIPLES "/home/scandi/DataStructureCouresDesign/tests/CMakeLists.txt;113;add_test;/home/scandi/DataStructureCouresDesign/tests/CMakeLists.txt;0;")
add_test(test_data_gen "/home/scandi/DataStructureCouresDesign/build/tests/test_data_gen")
set_tests_properties(test_data_gen PROPERTIES  PASS_REGULAR_EXPRESSION "\\[OK\\] all tests passed" WORKING_DIRECTORY "/home/scandi/DataStructureCouresDesign" _BACKTRACE_TRIPLES "/home/scandi/DataStructureCouresDesign/tests/CMakeLists.txt;127;add_test;/home/scandi/DataStructureCouresDesign/tests/CMakeLists.txt;0;")
