cmake_minimum_required(VERSION 3.20)
project(uvm_variant8 VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(uvm src/parser.cpp src/cli.cpp src/codec.cpp src/io.cpp)
target_include_directories(uvm PUBLIC src)
if(MSVC)
    target_compile_options(uvm PUBLIC /W4 /WX /permissive- /utf-8)
else()
    target_compile_options(uvm PUBLIC -Wall -Wextra -Wpedantic -Werror)
endif()

add_executable(assembler src/assembler_main.cpp)
target_link_libraries(assembler PRIVATE uvm)

include(CTest)
if(BUILD_TESTING)
    add_executable(unit_tests tests/unit_tests.cpp)
    target_link_libraries(unit_tests PRIVATE uvm)
    add_test(NAME unit_tests COMMAND unit_tests)
    add_test(NAME cli_tests COMMAND ${CMAKE_COMMAND}
        -DASSEMBLER=$<TARGET_FILE:assembler>
        -DSOURCE_DIR=${CMAKE_CURRENT_SOURCE_DIR}
        -DWORK_DIR=${CMAKE_CURRENT_BINARY_DIR}/cli-tests/$<CONFIG>
        -P ${CMAKE_CURRENT_SOURCE_DIR}/tests/cli_tests.cmake)
endif()
