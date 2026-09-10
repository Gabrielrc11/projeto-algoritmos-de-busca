cmake_minimum_required(VERSION 3.18)
project(SearchAlgorithms VERSION 0.1 LANGUAGES CXX )

set(CMAKE_EXPORT_COMPILE_COMMANDS 1)

### [1] This creates a static lib with all the searching algorihtms 
set( SEARCHING_LIB "sa" ) # sa is short for searching algorithms
add_subdirectory(./lib_search)

### [2] The testing library.
set( TEST_LIB "tm" )
add_subdirectory(./tm) # This will ask this lib to be build

### [3] Build the testing driver app
set ( TEST_DRIVER "all_tests")
add_subdirectory(./tests)

### [4] Build the timing example app
set ( APP_TIMING "timing")
add_subdirectory(./timing_app)

### [5] The target to run the tests with 'make run_tests'
# if you with to build & run tests with a single command,
# as in `cmake --build build --target run_tests`
add_custom_target(
    run_tests
    COMMAND ${TEST_DRIVER} 2> /dev/null 
    DEPENDS ${SEARCHING_LIB}
)
