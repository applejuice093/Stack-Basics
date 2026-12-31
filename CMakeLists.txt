# CMake build, an alternative to the Makefile that also works with MSVC and
# IDEs such as Visual Studio, CLion or VS Code.
#
#   cmake -S . -B build-cmake
#   cmake --build build-cmake
#   ctest --test-dir build-cmake --output-on-failure
cmake_minimum_required(VERSION 3.14)
project(StackBasics LANGUAGES C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)

if(MSVC)
  add_compile_options(/W4)
else()
  add_compile_options(-Wall -Wextra -pedantic)
endif()

# Leave empty to use the default defined in src/stack.h.
set(STACK_CAPACITY "" CACHE STRING "Maximum number of values each stack can hold")
if(NOT "${STACK_CAPACITY}" STREQUAL "")
  if(NOT STACK_CAPACITY MATCHES "^[1-9][0-9]*$")
    message(FATAL_ERROR "STACK_CAPACITY must be a positive integer, got '${STACK_CAPACITY}'")
  endif()
endif()

add_library(stack STATIC src/stack.c)
target_include_directories(stack PUBLIC src)
# PUBLIC propagates the capacity to every target because it changes the
# layout of the Stack structure.
if(NOT "${STACK_CAPACITY}" STREQUAL "")
  target_compile_definitions(stack PUBLIC STACK_MAX=${STACK_CAPACITY})
endif()

add_executable(stack_demo src/main.c)
target_link_libraries(stack_demo PRIVATE stack)

add_executable(balanced_brackets examples/balanced_brackets.c)
target_link_libraries(balanced_brackets PRIVATE stack)

add_executable(postfix_eval examples/postfix_eval.c)
target_link_libraries(postfix_eval PRIVATE stack)

add_executable(infix_to_postfix examples/infix_to_postfix.c)
target_link_libraries(infix_to_postfix PRIVATE stack)

enable_testing()

# The tests use assert(), so make sure NDEBUG is never defined for them.
add_executable(test_stack tests/test_stack.c)
target_link_libraries(test_stack PRIVATE stack)
if(MSVC)
  target_compile_options(test_stack PRIVATE /UNDEBUG)
else()
  target_compile_options(test_stack PRIVATE -UNDEBUG)
endif()
add_test(NAME stack COMMAND test_stack)

add_executable(test_brackets tests/test_brackets.c examples/balanced_brackets.c)
target_link_libraries(test_brackets PRIVATE stack)
target_compile_definitions(test_brackets PRIVATE NO_MAIN)
if(MSVC)
  target_compile_options(test_brackets PRIVATE /UNDEBUG)
else()
  target_compile_options(test_brackets PRIVATE -UNDEBUG)
endif()
add_test(NAME brackets COMMAND test_brackets)

add_executable(test_postfix tests/test_postfix.c examples/postfix_eval.c)
target_link_libraries(test_postfix PRIVATE stack)
target_compile_definitions(test_postfix PRIVATE NO_MAIN)
if(MSVC)
  target_compile_options(test_postfix PRIVATE /UNDEBUG)
else()
  target_compile_options(test_postfix PRIVATE -UNDEBUG)
endif()
add_test(NAME postfix COMMAND test_postfix)

add_executable(test_infix tests/test_infix.c examples/infix_to_postfix.c
                          examples/postfix_eval.c)
target_link_libraries(test_infix PRIVATE stack)
target_compile_definitions(test_infix PRIVATE NO_MAIN)
if(MSVC)
  target_compile_options(test_infix PRIVATE /UNDEBUG)
else()
  target_compile_options(test_infix PRIVATE -UNDEBUG)
endif()
add_test(NAME infix COMMAND test_infix)

find_program(SH_PROGRAM sh)
if(SH_PROGRAM)
  add_test(NAME demo
           COMMAND ${SH_PROGRAM} tests/demo_test.sh $<TARGET_FILE:stack_demo>
           WORKING_DIRECTORY ${CMAKE_SOURCE_DIR})
  add_test(NAME brackets_cli
           COMMAND ${SH_PROGRAM} tests/brackets_cli_test.sh
                   $<TARGET_FILE:balanced_brackets>
           WORKING_DIRECTORY ${CMAKE_SOURCE_DIR})
  add_test(NAME postfix_cli
           COMMAND ${SH_PROGRAM} tests/postfix_cli_test.sh
                   $<TARGET_FILE:postfix_eval>
           WORKING_DIRECTORY ${CMAKE_SOURCE_DIR})
  add_test(NAME infix_cli
           COMMAND ${SH_PROGRAM} tests/infix_cli_test.sh
                   $<TARGET_FILE:infix_to_postfix> $<TARGET_FILE:postfix_eval>
           WORKING_DIRECTORY ${CMAKE_SOURCE_DIR})
  add_test(NAME stdin_cli
           COMMAND ${SH_PROGRAM} tests/stdin_cli_test.sh
                   $<TARGET_FILE:balanced_brackets> $<TARGET_FILE:postfix_eval>
                   $<TARGET_FILE:infix_to_postfix>
           WORKING_DIRECTORY ${CMAKE_SOURCE_DIR})
endif()
