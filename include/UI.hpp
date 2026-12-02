#pragma once // Zapobiega wielokrotnemu dołączaniu tego pliku.

#include <SFML/Graphics.hpp> // Udostępnia kształty, okno i zdarzenia SFML.

class UI { // Definiujemy klasę odpowiedzialną za interfejs.
public: // Od tego miejsca funkcje są dostępne dla innych klas.

    UI(); // Konstruktor – przygotowuje wygląd interfejsu.

    void draw(sf::RenderWindow& window); // Rysuje elementy UI w oknie gry.

    bool handleEvent(
        const sf::Event& event, // Zdarzenie, np. kliknięcie myszką.
        const sf::RenderWindow& window // Okno potrzebne do przeliczenia pozycji myszy.
    ); // Zwraca true, jeśli kliknięto element interfejsu.

private: // Od tego miejsca elementy są dostępne tylko wewnątrz klasy.

    sf::CircleShape ball; // Okrąg reprezentujący piłkę.

    sf::RectangleShape clickButton; // Prostokąt reprezentujący przycisk.
};