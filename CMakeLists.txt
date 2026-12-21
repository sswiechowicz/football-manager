
cmake_minimum_required(VERSION 3.20)

project(FootballClicker LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Automatyczne pobieranie SFML
include(FetchContent)

FetchContent_Declare(
        SFML
        GIT_REPOSITORY https://github.com/SFML/SFML.git
        GIT_TAG 3.0.2
        GIT_SHALLOW ON
)

# Wyłączenie niepotrzebnych elementów SFML
set(SFML_BUILD_TEST_SUITE OFF CACHE BOOL "" FORCE)
set(SFML_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(SFML)

# Mechanika gry - Kacper
add_library(game_logic STATIC
        src/Game.cpp
        src/Card.cpp
)

target_include_directories(game_logic PUBLIC
        ${CMAKE_SOURCE_DIR}/include
)

# Interfejs graficzny - Stanley
add_executable(football_clicker
        src/main.cpp
        src/GameApp.cpp
        src/UI.cpp
)

target_include_directories(football_clicker PRIVATE
        ${CMAKE_SOURCE_DIR}/include
)

# Połączenie mechaniki z interfejsem
target_link_libraries(football_clicker PRIVATE
        game_logic
        SFML::Graphics
        SFML::Window
        SFML::System
)

# Testy
enable_testing()

add_executable(game_test tests/GameTest.cpp)
target_link_libraries(game_test PRIVATE game_logic)
add_test(NAME grass_counter COMMAND game_test)

add_executable(card_test tests/CardTest.cpp)
target_link_libraries(card_test PRIVATE game_logic)
add_test(NAME card_data COMMAND card_test)

add_executable(game_flow_test tests/GameFlowTest.cpp)
target_link_libraries(game_flow_test PRIVATE game_logic)
add_test(NAME game_flow COMMAND game_flow_test)
