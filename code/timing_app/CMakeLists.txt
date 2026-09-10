# [1] Setup the executable that will run the tests.
add_executable( ${APP_TIMING} timing_template.cpp)
set_target_properties( ${APP_TIMING} PROPERTIES CXX_STANDARD 17 )

# [2] Define where the binary will be output to.
set_target_properties(${APP_TIMING} PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})

# [3] Link tests compiled sources with the Searching lib.
target_link_libraries( ${APP_TIMING} PRIVATE ${SEARCHING_LIB} )

# [4] Define where to look for includes
target_include_directories( ${APP_TIMING} PRIVATE ${CMAKE_SOURCE_DIR}/lib_search )
