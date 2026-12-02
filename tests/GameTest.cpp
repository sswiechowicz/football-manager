#include "Game.h"

#include <iostream>

int main()
{
    Game game;

    if (game.getGrass() != 0)
    {
        std::cerr << "Początkowa ilość trawy powinna wynosić 0.\n";
        return 1;
    }

    for (int clicks = 1; clicks <= 3; ++clicks)
    {
        game.clickBall();

        if (game.getGrass() != clicks)
        {
            std::cerr << "Po " << clicks << " kliknięciach oczekiwano "
                      << clicks << " jednostek trawy, otrzymano "
                      << game.getGrass() << ".\n";
            return 1;
        }
    }

    return 0;
}
