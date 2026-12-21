#pragma once

#include <SFML/Graphics.hpp>
#include <optional>
#include <string>

enum class ClickTarget {
    None,
    Ball,
    ShopButton
};

class UI {
public:
    UI();

    void layout(sf::Vector2u windowSize);
    void setGrassCount(int count);

    void draw(sf::RenderWindow& window) const;
    ClickTarget handleEvent(const sf::Event& event, const sf::RenderWindow& window) const;

private:
    static void fitSpriteToBox(sf::Sprite& sprite, sf::FloatRect box, bool keepAspect = true);
    void updateGrassTextPosition();

    sf::Texture ballTexture;
    sf::Texture grassTexture;
    sf::Texture shopTexture;
    sf::Font font;

    std::optional<sf::Sprite> ballSprite;
    std::optional<sf::Sprite> grassSprite;
    std::optional<sf::Sprite> shopSprite;
    std::optional<sf::Text> grassText;

    bool hasBallTexture = false;
    bool hasGrassTexture = false;
    bool hasShopTexture = false;
    bool hasFont = false;

    float lastIconRightX = 0.f;
    float lastIconCenterY = 0.f;
    unsigned int lastCharSize = 48u;

    std::optional<sf::CircleShape> fallbackBall;
    std::optional<sf::RectangleShape> fallbackShopButton;
};