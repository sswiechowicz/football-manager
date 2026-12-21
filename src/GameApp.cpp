#include "GameApp.hpp"

#include <optional>
#include <cstdio>
#include <string>

GameApp::GameApp() {
    const auto desktop = sf::VideoMode::getDesktopMode();
    window.create(desktop, "Football Clicker", sf::Style::None, sf::State::Fullscreen);
    window.setFramerateLimit(60);

    if (backgroundTexture.loadFromFile("../assets/background.png")) {
        backgroundSprite.emplace(backgroundTexture);
        backgroundSprite->setColor(sf::Color::White);
        hasBackground = true;
        updateBackgroundScale();
    }

    ui.layout(window.getSize());
    ui.setGrassCount(game.getGrass());
    update();
}

void GameApp::run() {
    while (window.isOpen()) {
        processEvents();
        update();
        render();
    }
}

void GameApp::processEvents() {
    while (const std::optional event = window.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            window.close();
        }

        if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
            if (keyPressed->scancode == sf::Keyboard::Scancode::Escape) {
                window.close();
            }
        }

        if (const auto* resized = event->getIf<sf::Event::Resized>()) {
            sf::View view(sf::FloatRect(
                {0.f, 0.f},
                {static_cast<float>(resized->size.x), static_cast<float>(resized->size.y)}
            ));
            window.setView(view);
            updateBackgroundScale();
            ui.layout(resized->size);
        }

        const ClickTarget clicked = ui.handleEvent(*event, window);
        if (clicked == ClickTarget::Ball) {
            game.clickBall();
            ui.setGrassCount(game.getGrass());
        } else if (clicked == ClickTarget::ShopButton) {
            std::printf("Shop clicked! Current grass: %d\n", game.getGrass());
        }
    }
}

void GameApp::update() {
    if (game.getGrass() != lastRenderedGrass) {
        window.setTitle("Football Clicker | Grass: " + std::to_string(game.getGrass()));
        lastRenderedGrass = game.getGrass();
    }
}

void GameApp::render() {
    window.clear(sf::Color(40, 140, 60));

    if (hasBackground && backgroundSprite.has_value()) {
        window.draw(*backgroundSprite);
    }

    ui.draw(window);
    window.display();
}

void GameApp::updateBackgroundScale() {
    if (!hasBackground || !backgroundSprite.has_value()) {
        return;
    }

    const auto winSize = window.getSize();
    const auto texSize = backgroundTexture.getSize();

    if (texSize.x == 0 || texSize.y == 0) {
        return;
    }

    const float scaleX = static_cast<float>(winSize.x) / static_cast<float>(texSize.x);
    const float scaleY = static_cast<float>(winSize.y) / static_cast<float>(texSize.y);

    backgroundSprite->setPosition({0.f, 0.f});
    backgroundSprite->setScale({scaleX, scaleY});
}