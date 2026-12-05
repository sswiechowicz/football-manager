#ifndef GAME_H
#define GAME_H

class Game
{
public:
    static constexpr int packPrice = 10;

    void clickBall();
    bool spendGrass(int amount);
    bool buyPack();
    int getGrass() const;
    int getUnopenedPacks() const;

private:
    int grass = 0;
    int unopenedPacks = 0;
};

#endif
