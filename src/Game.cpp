#include "Game.h"

void Game::clickBall()
{
    ++grass;
}

bool Game::spendGrass(int amount)
{
    if (amount <= 0 || amount > grass)
    {
        return false;
    }

    grass -= amount;
    return true;
}

bool Game::buyPack()
{
    if (!spendGrass(packPrice))
    {
        return false;
    }

    ++unopenedPacks;
    return true;
}

int Game::getGrass() const
{
    return grass;
}

int Game::getUnopenedPacks() const
{
    return unopenedPacks;
}
