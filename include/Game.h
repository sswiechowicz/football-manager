#ifndef GAME_H
#define GAME_H

#include "Card.h"

#include <optional>
#include <random>
#include <vector>

struct GameProgress
{
    int grass = 0;
    int unopenedPacks = 0;
    std::vector<int> collectedCardIds;
};

struct PackResult
{
    Card card;
    bool isDuplicate;
};

class Game
{
public:
    static constexpr int packPrice = 10;

    Game() = default;
    explicit Game(std::vector<Card> cards);

    void clickBall();
    bool spendGrass(int amount);
    bool buyPack();
    std::optional<PackResult> openPack();
    bool isWon() const;
    void reset();

    int getGrass() const;
    int getUnopenedPacks() const;
    const std::vector<Card>& getCards() const;
    GameProgress getProgress() const;
    bool restoreProgress(GameProgress savedProgress);

private:
    std::vector<Card> cards;
    GameProgress progress;
    std::mt19937 randomEngine{std::random_device{}()};
};

#endif
