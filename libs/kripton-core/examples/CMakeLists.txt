cmake_minimum_required(VERSION 3.14)

project(kriptoncore_examples LANGUAGES CXX)

# Find the static library built in the parent directory
set(KRIPTONCORE_ROOT "${CMAKE_SOURCE_DIR}/..")
set(KRIPTONCORE_LIB "${KRIPTONCORE_ROOT}/build/libkriptoncore.a")

add_executable(basic_password_generation basic_password_generation.cpp)

# Include headers from parent include directory
target_include_directories(basic_password_generation PRIVATE
    ${KRIPTONCORE_ROOT}/include
)

# Link the static library and sodium
target_link_libraries(basic_password_generation
    PRIVATE
        ${KRIPTONCORE_LIB}
        sodium
)
