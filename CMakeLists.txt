cmake_minimum_required(VERSION 3.20)
project(FootballClicker)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(
        SFML
        GIT_REPOSITORY https://github.com/SFML/SFML.git
        GIT_TAG 3.0.2
        GIT_SHALLOW ON
)
FetchContent_MakeAvailable(SFML)

add_executable(FootballClicker
        src/main.cpp
        src/GameApp.cpp
        src/UI.cpp
)

target_include_directories(FootballClicker PRIVATE include)
target_link_libraries(FootballClicker PRIVATE SFML::Graphics)