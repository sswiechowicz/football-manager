#include "UI.hpp"

#include <algorithm>

UI::UI() {
    if (ballTexture.loadFromFile("../assets/ball.png")) {
        ballSprite.emplace(ballTexture);
        ballSprite->setColor(sf::Color::White);
        hasBallTexture = true;
    } else {
        fallbackBall.emplace(70.f);
        fallbackBall->setFillColor(sf::Color::White);
        fallbackBall->setOutlineColor(sf::Color::Black);
        fallbackBall->setOutlineThickness(3.f);
    }

    if (grassTexture.loadFromFile("../assets/grass.png")) {
        grassSprite.emplace(grassTexture);
        grassSprite->setColor(sf::Color::White);
        hasGrassTexture = true;
    }

    if (shopTexture.loadFromFile("../assets/shop_button.png")) {
        shopSprite.emplace(shopTexture);
        shopSprite->setColor(sf::Color::White);
        hasShopTexture = true;
    } else {
        fallbackShopButton.emplace(sf::Vector2f{120.f, 120.f});
        fallbackShopButton->setFillColor(sf::Color(80, 210, 40));
        fallbackShopButton->setOutlineColor(sf::Color(20, 70, 15));
        fallbackShopButton->setOutlineThickness(4.f);
    }

    const bool loadedCustomFont = font.openFromFile("../assets/font.ttf");
    const bool loadedFallbackFont = !loadedCustomFont &&
        (font.openFromFile("C:/Windows/Fonts/arial.ttf") ||
         font.openFromFile("C:/Windows/Fonts/segoeui.ttf"));

    if (loadedCustomFont || loadedFallbackFont) {
        grassText.emplace(font, "0", 64u);
        grassText->setFillColor(sf::Color(35, 80, 140));
        grassText->setOutlineColor(sf::Color::White);
        grassText->setOutlineThickness(4.f);
        hasFont = true;
    }
}

void UI::fitSpriteToBox(sf::Sprite& sprite, sf::FloatRect box, bool keepAspect) {
    const sf::Vector2u texSize = sprite.getTexture().getSize();
    if (texSize.x == 0u || texSize.y == 0u || box.size.x <= 0.f || box.size.y <= 0.f) {
        return;
    }

    const float sx = box.size.x / static_cast<float>(texSize.x);
    const float sy = box.size.y / static_cast<float>(texSize.y);

    if (keepAspect) {
        const float scale = std::min(sx, sy);
        sprite.setScale({scale, scale});
        const sf::FloatRect bounds = sprite.getGlobalBounds();
        sprite.setPosition({
            box.position.x + (box.size.x - bounds.size.x) * 0.5f,
            box.position.y + (box.size.y - bounds.size.y) * 0.5f
        });
    } else {
        sprite.setScale({sx, sy});
        sprite.setPosition(box.position);
    }
}

void UI::updateGrassTextPosition() {
    if (!hasFont || !grassText.has_value()) {
        return;
    }

    grassText->setCharacterSize(lastCharSize);
    const sf::FloatRect textBounds = grassText->getLocalBounds();
    const float gap = static_cast<float>(lastCharSize) * 0.25f;

    grassText->setPosition({
        lastIconRightX + gap - textBounds.position.x,
        lastIconCenterY - (textBounds.size.y * 0.5f) - textBounds.position.y
    });
}

void UI::layout(sf::Vector2u windowSize) {
    const float w = static_cast<float>(windowSize.x);
    const float h = static_cast<float>(windowSize.y);
    const float minSide = std::min(w, h);

    // 1. Ikona trawy i licznik tuż obok niej na górze
    const float topBarY = h * 0.03f;
    const float iconSize = minSide * 0.12f;
    const sf::FloatRect grassBox{
        {w * 0.43f - iconSize * 0.5f, topBarY},
        {iconSize, iconSize}
    };

    if (hasGrassTexture && grassSprite.has_value()) {
        fitSpriteToBox(*grassSprite, grassBox, true);
        const sf::FloatRect gBounds = grassSprite->getGlobalBounds();
        lastIconRightX = gBounds.position.x + gBounds.size.x;
        lastIconCenterY = gBounds.position.y + gBounds.size.y * 0.5f;
    } else {
        lastIconRightX = grassBox.position.x + grassBox.size.x;
        lastIconCenterY = grassBox.position.y + grassBox.size.y * 0.5f;
    }

    lastCharSize = static_cast<unsigned int>(std::max(28.f, minSide * 0.09f));
    updateGrassTextPosition();

    // 2. Piłka na środku ekranu (zachowanie proporcji koła)
    const float ballSize = minSide * 0.34f;
    const sf::FloatRect ballBox{
        {(w - ballSize) * 0.5f, h * 0.49f - ballSize * 0.5f},
        {ballSize, ballSize}
    };

    if (hasBallTexture && ballSprite.has_value()) {
        fitSpriteToBox(*ballSprite, ballBox, true);
    } else if (fallbackBall.has_value()) {
        const float radius = ballSize * 0.5f;
        fallbackBall->setRadius(radius);
        fallbackBall->setPosition({
            ballBox.position.x + (ballBox.size.x - radius * 2.f) * 0.5f,
            ballBox.position.y + (ballBox.size.y - radius * 2.f) * 0.5f
        });
    }

    // 3. Przycisk sklepu pod piłką
    const float shopSize = minSide * 0.14f;
    const sf::FloatRect shopBox{
        {(w - shopSize) * 0.5f, ballBox.position.y + ballBox.size.y + h * 0.04f},
        {shopSize, shopSize}
    };

    if (hasShopTexture && shopSprite.has_value()) {
        fitSpriteToBox(*shopSprite, shopBox, true);
    } else if (fallbackShopButton.has_value()) {
        fallbackShopButton->setSize({shopSize, shopSize});
        fallbackShopButton->setPosition(shopBox.position);
    }
}

void UI::setGrassCount(int count) {
    if (hasFont && grassText.has_value()) {
        grassText->setString(std::to_string(count));
        updateGrassTextPosition();
    }
}

void UI::draw(sf::RenderWindow& window) const {
    if (hasGrassTexture && grassSprite.has_value()) {
        window.draw(*grassSprite);
    }
    if (hasFont && grassText.has_value()) {
        window.draw(*grassText);
    }

    if (hasBallTexture && ballSprite.has_value()) {
        window.draw(*ballSprite);
    } else if (fallbackBall.has_value()) {
        window.draw(*fallbackBall);
    }

    if (hasShopTexture && shopSprite.has_value()) {
        window.draw(*shopSprite);
    } else if (fallbackShopButton.has_value()) {
        window.draw(*fallbackShopButton);
    }
}

ClickTarget UI::handleEvent(const sf::Event& event, const sf::RenderWindow& window) const {
    const auto* mouse = event.getIf<sf::Event::MouseButtonPressed>();
    if (!mouse || mouse->button != sf::Mouse::Button::Left) {
        return ClickTarget::None;
    }

    const sf::Vector2f mousePos = window.mapPixelToCoords(mouse->position);

    if (hasBallTexture && ballSprite.has_value()) {
        if (ballSprite->getGlobalBounds().contains(mousePos)) {
            return ClickTarget::Ball;
        }
    } else if (fallbackBall.has_value()) {
        if (fallbackBall->getGlobalBounds().contains(mousePos)) {
            return ClickTarget::Ball;
        }
    }

    if (hasShopTexture && shopSprite.has_value()) {
        if (shopSprite->getGlobalBounds().contains(mousePos)) {
            return ClickTarget::ShopButton;
        }
    } else if (fallbackShopButton.has_value()) {
        if (fallbackShopButton->getGlobalBounds().contains(mousePos)) {
            return ClickTarget::ShopButton;
        }
    }

    return ClickTarget::None;
}