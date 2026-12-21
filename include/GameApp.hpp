#pragma once

#include <SFML/Graphics.hpp>
#include <optional>
#include "UI.hpp"

class GameApp {
public:
    GameApp();
    void run();

private:
    void processEvents();
    void update();
    void render();
    void updateBackgroundScale();

    sf::RenderWindow window;
    UI ui;

    sf::Texture backgroundTexture;
    std::optional<sf::Sprite> backgroundSprite;
    bool hasBackground = false;

    int grass = 0;
    int lastRenderedGrass = -1;
};