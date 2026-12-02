#include "Game.h"

void Game::clickBall()
{
    ++grass;
}

int Game::getGrass() const
{
    return grass;
}
