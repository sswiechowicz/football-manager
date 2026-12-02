#include "Game.hpp" // Dołącza deklarację klasy Game.

#include <string> // Udostępnia std::to_string.

// Konstruktor klasy Game.
Game::Game()
    : window(sf::VideoMode({800u, 600u}), "Football Clicker") {

    // Ustawia maksymalną liczbę klatek na sekundę.
    window.setFramerateLimit(60);
}

// Główna pętla gry.
void Game::run() {

    // Gra działa tak długo, jak długo okno jest otwarte.
    while (window.isOpen()) {

        // Obsługuje zdarzenia, np. kliknięcia i zamknięcie okna.
        processEvents();

        // Aktualizuje stan gry.
        update();

        // Rysuje wszystko na ekranie.
        render();
    }
}

// Obsługa zdarzeń użytkownika.
void Game::processEvents() {

    // Pobiera wszystkie oczekujące zdarzenia.
    while (const std::optional event = window.pollEvent()) {

        // Sprawdza, czy użytkownik zamknął okno.
        if (event->is<sf::Event::Closed>()) {
            window.close(); // Zamyka okno.
        }

        // Przekazuje zdarzenie do interfejsu.
        // Jeśli UI zwróci true, oznacza to kliknięcie jego elementu.
        if (ui.handleEvent(*event, window)) {

            // Dodaje jeden punkt Grass.
            grass++;
        }
    }
}

// Aktualizacja stanu gry.
void Game::update() {

    // Aktualizuje tytuł okna, żeby pokazać aktualny wynik.
    window.setTitle("Football Clicker | Grass: " + std::to_string(grass));
}

// Rysowanie gry.
void Game::render() {

    // Czyści poprzednią klatkę i ustawia zielone tło.
    window.clear(sf::Color(40, 140, 60));

    // Rysuje interfejs.
    ui.draw(window);

    // Wyświetla gotową klatkę na ekranie.
    window.display();
}