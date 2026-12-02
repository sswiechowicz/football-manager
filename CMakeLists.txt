# Ustawia minimalną wymaganą wersję CMake.
cmake_minimum_required(VERSION 3.20)

# Ustawia nazwę naszego projektu.
project(FootballClicker)

# Wymaga standardu C++17.
set(CMAKE_CXX_STANDARD 17)

# Wymusza używanie C++17.
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Dołącza mechanizm pobierania bibliotek z internetu.
include(FetchContent)

# Informuje CMake, skąd ma pobrać SFML.
FetchContent_Declare(
        SFML
        GIT_REPOSITORY https://github.com/SFML/SFML.git
        GIT_TAG 3.0.2
        GIT_SHALLOW ON
)

# Pobiera SFML i dodaje je do projektu.
FetchContent_MakeAvailable(SFML)

# Tworzy program z podanych plików źródłowych.
add_executable(FootballClicker
        src/main.cpp
        src/Game.cpp
        src/UI.cpp
)

# Informuje kompilator, gdzie znajdują się pliki nagłówkowe.
target_include_directories(FootballClicker PRIVATE include)

# Łączy nasz program z modułem graficznym SFML.
target_link_libraries(FootballClicker PRIVATE SFML::Graphics)