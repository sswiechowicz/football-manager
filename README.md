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








dddddddd


C:/Users/student/Desktop/football-manager/cmake-build-debug/_deps/flac-src/src/share/win_utf8_io/win_utf8_io.c: In function 'get_utf8_argv':
C:/Users/student/Desktop/football-manager/cmake-build-debug/_deps/flac-src/src/share/win_utf8_io/win_utf8_io.c:132:29: warning: cast between incompatible function types from 'FARPROC' {aka 'long long int (*)()'} to 'int (*)(int *, wchar_t ***, wchar_t ***, int,  int *)' {aka 'int (*)(int *, short unsigned int ***, short unsigned int ***, int,  int *)'} [-Wcast-function-type]
  132 |         if ((wgetmainargs = (wgetmainargs_t)GetProcAddress(handle, "__wgetmainargs")) == NULL) {
      |                             ^
[174/228] Building CXX object CMakeFiles/card_test.dir/tests/CardTest.cpp.obj
[175/228] Building C object _deps/flac-build/src/libFLAC/CMakeFiles/FLAC.dir/ogg_helper.c.obj
[176/228] Building CXX object CMakeFiles/game_test.dir/tests/GameTest.cpp.obj
[177/228] Building CXX object CMakeFiles/football_clicker.dir/src/GameApp.cpp.obj
FAILED: CMakeFiles/football_clicker.dir/src/GameApp.cpp.obj 
C:\mingw64\bin\c++.exe -DSFML_STATIC -IC:/Users/student/Desktop/football-manager/include -IC:/Users/student/Desktop/football-manager/cmake-build-debug/_deps/sfml-src/include -g -std=c++17 -fdiagnostics-color=always -MD -MT CMakeFiles/football_clicker.dir/src/GameApp.cpp.obj -MF CMakeFiles\football_clicker.dir\src\GameApp.cpp.obj.d -o CMakeFiles/football_clicker.dir/src/GameApp.cpp.obj -c C:/Users/student/Desktop/football-manager/src/GameApp.cpp
In file included from C:/Users/student/Desktop/football-manager/src/GameApp.cpp:1:
C:/Users/student/Desktop/football-manager/include/GameApp.hpp:25:5: error: 'Game' does not name a type; did you mean 'GameApp'?
   25 |     Game game;
      |     ^~~~
      |     GameApp
C:/Users/student/Desktop/football-manager/src/GameApp.cpp: In constructor 'GameApp::GameApp()':
C:/Users/student/Desktop/football-manager/src/GameApp.cpp:20:22: error: 'grass' was not declared in this scope
   20 |     ui.setGrassCount(grass);
      |                      ^~~~~
C:/Users/student/Desktop/football-manager/src/GameApp.cpp: In member function 'void GameApp::processEvents()':
C:/Users/student/Desktop/football-manager/src/GameApp.cpp:56:13: error: 'game' was not declared in this scope
   56 |             game.clickBall();
      |             ^~~~
C:/Users/student/Desktop/football-manager/src/GameApp.cpp:57:30: error: 'grass' was not declared in this scope
   57 |             ui.setGrassCount(grass);
      |                              ^~~~~
C:/Users/student/Desktop/football-manager/src/GameApp.cpp:59:62: error: 'grass' was not declared in this scope
   59 |             std::printf("Shop clicked! Current grass: %d\n", grass);
      |                                                              ^~~~~
C:/Users/student/Desktop/football-manager/src/GameApp.cpp: In member function 'void GameApp::update()':
C:/Users/student/Desktop/football-manager/src/GameApp.cpp:65:9: error: 'grass' was not declared in this scope
   65 |     if (grass != lastRenderedGrass) {
      |         ^~~~~
[178/228] Building CXX object _deps/sfml-build/src/SFML/Main/CMakeFiles/sfml-main.dir/MainWin32.cpp.obj
[179/228] Building CXX object CMakeFiles/game_flow_test.dir/tests/GameFlowTest.cpp.obj
[180/228] Building CXX object CMakeFiles/football_clicker.dir/src/main.cpp.obj
FAILED: CMakeFiles/football_clicker.dir/src/main.cpp.obj 
C:\mingw64\bin\c++.exe -DSFML_STATIC -IC:/Users/student/Desktop/football-manager/include -IC:/Users/student/Desktop/football-manager/cmake-build-debug/_deps/sfml-src/include -g -std=c++17 -fdiagnostics-color=always -MD -MT CMakeFiles/football_clicker.dir/src/main.cpp.obj -MF CMakeFiles\football_clicker.dir\src\main.cpp.obj.d -o CMakeFiles/football_clicker.dir/src/main.cpp.obj -c C:/Users/student/Desktop/football-manager/src/main.cpp
In file included from C:/Users/student/Desktop/football-manager/src/main.cpp:1:
C:/Users/student/Desktop/football-manager/include/GameApp.hpp:25:5: error: 'Game' does not name a type; did you mean 'GameApp'?
   25 |     Game game;
      |     ^~~~
      |     GameApp
[181/228] Building CXX object _deps/sfml-build/src/SFML/Network/CMakeFiles/sfml-network.dir/Ftp.cpp.obj

