# Football Clicker ⚽

## Opis projektu

Football Clicker to gra komputerowa tworzona w języku C++, polegająca na klikaniu piłki, zdobywaniu wirtualnej waluty w postaci trawy oraz kolekcjonowaniu kart piłkarzy.

Gracz wykorzystuje zdobytą trawę do kupowania paczek zawierających losowe karty. Celem gry jest zebranie wszystkich dostępnych kart i ukończenie kolekcji.

## Główne funkcjonalności

- Zdobywanie trawy poprzez klikanie piłki.
- System kupowania paczek.
- Losowanie kart piłkarzy.
- Różne poziomy rzadkości kart.
- Zarządzanie kolekcją.
- Obsługa duplikatów kart.
- Graficzny interfejs użytkownika.
- Zapisywanie i wczytywanie postępu gry.
- Zakończenie gry po skompletowaniu kolekcji.

## Technologie

- C++ – język programowania.
- SFML 3 – proponowana biblioteka graficzna.
- SQLite – proponowana baza danych.
- CMake – konfiguracja i budowanie projektu.
- CLion – środowisko programistyczne.
- Git i GitHub – kontrola wersji oraz współpraca zespołowa.

## Podział obowiązków

| Członek zespołu | Odpowiedzialność |
|---|---|
| Jakub | Baza danych i zapis postępu |
| Kacper | Mechanika i logika gry |
| Stanley | Interfejs graficzny |

## Struktura projektu

- `src/` – pliki źródłowe C++.
- `include/` – pliki nagłówkowe.
- `assets/` – zasoby graficzne i czcionki.
- `database/` – pliki związane z bazą danych.
- `docs/` – dokumentacja i podział obowiązków.
- `tests/` – testy projektu.

## Zasady współpracy

- Każdy członek zespołu pracuje na swojej gałęzi.
- Commity powinny opisywać konkretne wykonane zmiany.
- Przed połączeniem zmian należy sprawdzić poprawność działania kodu.
- Gałąź main powinna zawierać działającą wersję projektu.
- Zadania i postępy są dokumentowane w folderze docs.

## Status projektu

Projekt w trakcie tworzenia.
cmake_minimum_required(VERSION 3.20)
project(FootballClicker)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Pobieranie SFML
include(FetchContent)

FetchContent_Declare(
    SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 3.0.2
    GIT_SHALLOW ON
)

FetchContent_MakeAvailable(SFML)

# Mechanika gry - Kacper
add_library(game_logic STATIC
    src/Game.cpp
    src/Card.cpp
)

target_include_directories(game_logic PUBLIC include)

# Interfejs graficzny - Stanley
add_executable(FootballClicker
    src/main.cpp
    src/GameApp.cpp
    src/UI.cpp
)

target_include_directories(FootballClicker PRIVATE include)

# Połączenie mechaniki z interfejsem
target_link_libraries(FootballClicker PRIVATE
    game_logic
    SFML::Graphics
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
