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

    if (game.spendGrass(4) || game.spendGrass(-1) || game.spendGrass(0) ||
        game.getGrass() != 3)
    {
        std::cerr << "Błędna kwota powinna zostać odrzucona bez zmiany salda.\n";
        return 1;
    }

    if (!game.spendGrass(2) || game.getGrass() != 1 ||
        !game.spendGrass(1) || game.getGrass() != 0)
    {
        std::cerr << "Wydanie trawy powinno odjąć dokładnie podaną kwotę.\n";
        return 1;
    }

    for (int clicks = 0; clicks < Game::packPrice - 1; ++clicks)
    {
        game.clickBall();
    }

    if (game.getUnopenedPacks() != 0 || game.buyPack() ||
        game.getGrass() != Game::packPrice - 1 || game.getUnopenedPacks() != 0)
    {
        std::cerr << "Przy braku trawy zakup powinien pozostawić saldo i liczbę paczek bez zmian.\n";
        return 1;
    }

    game.clickBall();
    if (!game.buyPack() || game.getGrass() != 0 || game.getUnopenedPacks() != 1)
    {
        std::cerr << "Zakup za dokładną cenę powinien wydać całą trawę i dodać jedną paczkę.\n";
        return 1;
    }

    for (int clicks = 0; clicks < Game::packPrice + 1; ++clicks)
    {
        game.clickBall();
    }

    if (!game.buyPack() || game.getGrass() != 1 || game.getUnopenedPacks() != 2)
    {
        std::cerr << "Drugi zakup powinien dodać kolejną paczkę i odjąć tylko jej cenę.\n";
        return 1;
    }

    return 0;
}
