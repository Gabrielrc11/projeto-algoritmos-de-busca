#== SETTING LIBRARY ==#
add_library(${SEARCHING_LIB} ./searching.cpp)
set_target_properties(${SEARCHING_LIB} PROPERTIES
    VERSION ${PROJECT_VERSION}
    SOVERSION 1
    PUBLIC_HEADER ./searching.hpp)
# Make header available for other targets in the project.
target_include_directories(${SEARCHING_LIB} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR} .)
target_compile_features( ${SEARCHING_LIB} PRIVATE cxx_std_17 )
target_compile_options( ${SEARCHING_LIB} PRIVATE -Wall -pedantic -O3)
