cmake_minimum_required(VERSION 3.20)
project(PathWars LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find Qt6
find_package(Qt6 6.2 REQUIRED COMPONENTS Core WebSockets)

add_executable(pathwars
    src/main.cpp
    src/GameServer.cpp
    src/Grid.cpp
    src/Agent.cpp
    src/Physics.cpp
    src/DStarLite.cpp
    src/CBS.cpp
    src/WebSocketServer.cpp
)

target_include_directories(pathwars PRIVATE include)

target_link_libraries(pathwars
    Qt6::Core
    Qt6::WebSockets
)

# Enable warnings
if (MSVC)
  target_compile_options(pathwars PRIVATE /W4 /permissive-)
else()
  target_compile_options(pathwars PRIVATE -Wall -Wextra -Wpedantic)
endif()

# Tests (header-only minimal)
add_executable(run_tests tests/test_basic.cpp
    src/Grid.cpp
    src/Agent.cpp
    src/Physics.cpp
    src/DStarLite.cpp
    src/CBS.cpp
)
target_include_directories(run_tests PRIVATE include)
