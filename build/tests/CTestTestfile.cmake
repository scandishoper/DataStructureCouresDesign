# CMake generated Testfile for 
# Source directory: /home/scandi/DataStructureCouresDesign/tests
# Build directory: /home/scandi/DataStructureCouresDesign/build/tests
# 
# This file includes the relevant testing commands required for 
# testing this directory and lists subdirectories to be tested as well.
add_test(test_version "/home/scandi/DataStructureCouresDesign/build/netdesign" "--version")
set_tests_properties(test_version PROPERTIES  PASS_REGULAR_EXPRESSION "\\[OK\\] version=0\\.1" _BACKTRACE_TRIPLES "/home/scandi/DataStructureCouresDesign/tests/CMakeLists.txt;2;add_test;/home/scandi/DataStructureCouresDesign/tests/CMakeLists.txt;0;")
