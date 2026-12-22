cmake_minimum_required(VERSION 3.16...3.24)
project(MiniRPC LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(FetchContent)
option(SOCKPP_BUILD_SHARED "Build shared sockpp" OFF)
option(SOCKPP_BUILD_STATIC "Build static sockpp" ON)
FetchContent_Declare(sockpp
    URL "${CMAKE_CURRENT_SOURCE_DIR}/third_party/sockpp-1.0.0.tar.gz"
    URL_HASH SHA256=818477fae6eb29b9daacef71a3d0c494de9e48f6fd267a7fc5a4c332db211bc5
)
FetchContent_MakeAvailable(sockpp)

add_library(protocol STATIC common/protocol.cpp)
target_include_directories(protocol PUBLIC common)

link_libraries(protocol sockpp-static)
add_executable(client client/main.cpp client/client.cpp)
add_executable(server server/main.cpp server/server.cpp)

enable_testing()
find_package(GTest CONFIG REQUIRED)
include(GoogleTest)
add_executable(protocol_tests tests/protocol_test.cpp server/server.cpp)
target_include_directories(protocol_tests PRIVATE server)
target_link_libraries(protocol_tests PRIVATE GTest::gtest_main)
gtest_discover_tests(protocol_tests)
