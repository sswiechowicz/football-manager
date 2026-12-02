#include "UI.hpp" // Dołącza deklarację klasy UI.

// Konstruktor klasy UI.
UI::UI() {

    // Ustawia promień piłki na 50 pikseli.
    ball.setRadius(50.f);

    // Ustawia pozycję piłki w oknie.
    ball.setPosition({350.f, 150.f});

    // Ustawia kolor piłki na biały.
    ball.setFillColor(sf::Color::White);

    // Ustawia kolor obramowania piłki na czarny.
    ball.setOutlineColor(sf::Color::Black);

    // Ustawia grubość obramowania piłki.
    ball.setOutlineThickness(3.f);

    // Ustawia rozmiar przycisku: szerokość 200, wysokość 60.
    clickButton.setSize({200.f, 60.f});

    // Ustawia pozycję przycisku.
    clickButton.setPosition({300.f, 400.f});

    // Ustawia kolor przycisku na niebieski.
    clickButton.setFillColor(sf::Color(50, 100, 220));
}

// Funkcja odpowiedzialna za rysowanie interfejsu.
void UI::draw(sf::RenderWindow& window) {

    // Rysuje piłkę w oknie gry.
    window.draw(ball);

    // Rysuje przycisk w oknie gry.
    window.draw(clickButton);
}

// Funkcja sprawdzająca, czy użytkownik kliknął element UI.
bool UI::handleEvent(
    const sf::Event& event,
    const sf::RenderWindow& window
) {

    // Sprawdza, czy zdarzenie jest kliknięciem przyciskiem myszy.
    if (const auto* mouse =
        event.getIf<sf::Event::MouseButtonPressed>()) {

        // Interesuje nas tylko lewy przycisk myszy.
        if (mouse->button != sf::Mouse::Button::Left) {
            return false; // Inny przycisk – nic nie robimy.
        }

        // Przelicza pozycję kursora na współrzędne okna gry.
        sf::Vector2f mousePosition =
            window.mapPixelToCoords(mouse->position);

        // Sprawdza, czy kliknięto piłkę.
        if (ball.getGlobalBounds().contains(mousePosition)) {
            return true; // Kliknięto piłkę.
        }

        // Sprawdza, czy kliknięto przycisk.
        if (clickButton.getGlobalBounds().contains(mousePosition)) {
            return true; // Kliknięto przycisk.
        }
    }

    // Jeśli nie kliknięto żadnego elementu, zwraca false.
    return false;
}