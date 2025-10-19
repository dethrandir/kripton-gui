cmake_minimum_required(VERSION 3.14)
project(kriptoncore VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Create static library target
add_library(kriptoncore STATIC
    src/KriptonCore.cpp
    src/PasswordUtils.cpp
    src/SecurityUtils.cpp
    src/EntropyUtils.cpp
)

target_include_directories(kriptoncore PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

# Link with libsodium
find_package(PkgConfig REQUIRED)
pkg_check_modules(SODIUM REQUIRED libsodium)
target_include_directories(kriptoncore PUBLIC ${SODIUM_INCLUDE_DIRS})
target_link_libraries(kriptoncore PUBLIC ${SODIUM_LIBRARIES})

# Optional: Test executable
#add_executable(kriptoncore_test tests/test.cpp)
#target_link_libraries(kriptoncore_test kriptoncore)

add_executable(kripton tools/basic_api_tool.cpp)
target_link_libraries(kripton kriptoncore)