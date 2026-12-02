#pragma once // Zapobiega wielokrotnemu dołączaniu pliku.

#include <SFML/Graphics.hpp> // Udostępnia klasę RenderWindow.

#include "UI.hpp" // Dołącza nasz interfejs.

class Game { // Definicja głównej klasy gry.
public: // Publiczne funkcje klasy.

    Game(); // Konstruktor przygotowujący grę.

    void run(); // Uruchamia główną pętlę gry.

private: // Prywatne elementy klasy.

    void processEvents(); // Obsługuje zdarzenia użytkownika.

    void update(); // Aktualizuje stan gry.

    void render(); // Rysuje aktualny obraz gry.

    sf::RenderWindow window; // Okno naszej gry.

    UI ui; // Obiekt odpowiedzialny za interfejs.

    int grass = 0; // Liczba zdobytych punktów Grass.
};