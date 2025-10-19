cmake_minimum_required(VERSION 3.14)
project(kriptoncore_tests LANGUAGES CXX)

# Find the static library built in the parent directory
set(KRIPTONCORE_ROOT "${CMAKE_SOURCE_DIR}/..")
set(KRIPTONCORE_LIB "${KRIPTONCORE_ROOT}/build/libkriptoncore.a")

add_executable(kriptoncore_test test.cpp)

# Include headers from parent include directory
 target_include_directories(kriptoncore_test PRIVATE
    ${KRIPTONCORE_ROOT}/include
)

# Link the static library and sodium
 target_link_libraries(kriptoncore_test
    PRIVATE
        ${KRIPTONCORE_LIB}
        sodium
)
