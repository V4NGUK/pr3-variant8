cmake_minimum_required(VERSION 3.20)
project(uvm_variant8 VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(uvm src/parser.cpp src/cli.cpp src/codec.cpp src/io.cpp src/machine.cpp)
target_include_directories(uvm PUBLIC src)
if(MSVC)
    target_compile_options(uvm PUBLIC /W4 /WX /permissive- /utf-8)
else()
    target_compile_options(uvm PUBLIC -Wall -Wextra -Wpedantic -Werror)
endif()

add_executable(assembler src/assembler_main.cpp)
target_link_libraries(assembler PRIVATE uvm)
add_executable(interpreter src/interpreter_main.cpp)
target_link_libraries(interpreter PRIVATE uvm)

include(CTest)
function(add_example_test name first last)
    add_test(NAME ${name}_example COMMAND ${CMAKE_COMMAND}
        -DASSEMBLER=$<TARGET_FILE:assembler>
        -DINTERPRETER=$<TARGET_FILE:interpreter>
        -DSOURCE_DIR=${CMAKE_CURRENT_SOURCE_DIR}
        -DWORK_DIR=${CMAKE_CURRENT_BINARY_DIR}/example-tests/$<CONFIG>
        -DEXAMPLE=${name} -DFIRST=${first} -DLAST=${last}
        -P ${CMAKE_CURRENT_SOURCE_DIR}/tests/example_test.cmake)
endfunction()

if(BUILD_TESTING)
    add_executable(unit_tests tests/unit_tests.cpp)
    target_link_libraries(unit_tests PRIVATE uvm)
    add_test(NAME unit_tests COMMAND unit_tests)
    add_executable(vm_tests tests/vm_tests.cpp)
    target_link_libraries(vm_tests PRIVATE uvm)
    add_test(NAME vm_tests COMMAND vm_tests)
    add_test(NAME cli_tests COMMAND ${CMAKE_COMMAND}
        -DASSEMBLER=$<TARGET_FILE:assembler>
        -DSOURCE_DIR=${CMAKE_CURRENT_SOURCE_DIR}
        -DWORK_DIR=${CMAKE_CURRENT_BINARY_DIR}/cli-tests/$<CONFIG>
        -P ${CMAKE_CURRENT_SOURCE_DIR}/tests/cli_tests.cmake)
    add_test(NAME interpreter_cli_tests COMMAND ${CMAKE_COMMAND}
        -DASSEMBLER=$<TARGET_FILE:assembler>
        -DINTERPRETER=$<TARGET_FILE:interpreter>
        -DSOURCE_DIR=${CMAKE_CURRENT_SOURCE_DIR}
        -DWORK_DIR=${CMAKE_CURRENT_BINARY_DIR}/interpreter-tests/$<CONFIG>
        -P ${CMAKE_CURRENT_SOURCE_DIR}/tests/interpreter_cli_tests.cmake)
    add_example_test(compare 600 602)
    add_example_test(vectors_mixed 1100 1109)
    add_example_test(vectors_equal 1100 1109)
    add_example_test(vectors_bounds 1100 1109)
    add_executable(vector_tests tests/vector_tests.cpp)
    target_link_libraries(vector_tests PRIVATE uvm)
    add_test(NAME vector_tests COMMAND vector_tests ${CMAKE_CURRENT_SOURCE_DIR}/examples)
endif()
