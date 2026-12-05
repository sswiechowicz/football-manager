#include "Game.h"

#include <iostream>
#include <stdexcept>

int main()
{
    const Card first(1, "Jan Kowalski", "FC Przykład", Rarity::Common, 70, "");
    const Card second(2, "Adam Nowak", "FC Przykład", Rarity::Rare, 82, "");

    Game emptyGame;
    if (!emptyGame.restoreProgress({0, 1, {}}) ||
        emptyGame.openPack() || emptyGame.getUnopenedPacks() != 1 || emptyGame.isWon())
    {
        std::cerr << "Pusta pula nie powinna zużyć paczki ani zakończyć gry.\n";
        return 1;
    }

    try
    {
        Game invalidGame({first, first});
        std::cerr << "Pula z powtarzającym się ID powinna zostać odrzucona.\n";
        return 1;
    }
    catch (const std::invalid_argument&)
    {
        // Powtarzające się ID zostało odrzucone.
    }

    Game game({first, second});
    if (game.openPack() || !game.restoreProgress({12, 2, {1}}) ||
        game.restoreProgress({-1, 0, {}}) ||
        game.restoreProgress({0, -1, {}}) ||
        game.restoreProgress({0, 0, {99}}) ||
        game.restoreProgress({0, 0, {1, 1}}))
    {
        std::cerr << "Sprawdzenie otwierania lub danych zapisu nie powiodło się.\n";
        return 1;
    }

    const GameProgress saved = game.getProgress();
    if (saved.grass != 12 || saved.unopenedPacks != 2 ||
        saved.collectedCardIds != std::vector<int>{1})
    {
        std::cerr << "Niepoprawny zapis nie powinien zmienić stanu gry.\n";
        return 1;
    }

    const auto result = game.openPack();
    if (!result || game.getUnopenedPacks() != 1 || game.getGrass() != 12)
    {
        std::cerr << "Otwarcie powinno zużyć jedną paczkę.\n";
        return 1;
    }

    const bool drewDuplicate = result->card.getId() == 1;
    const auto expectedIds = drewDuplicate ? std::vector<int>{1} : std::vector<int>{1, 2};
    if (result->isDuplicate != drewDuplicate ||
        game.getProgress().collectedCardIds != expectedIds ||
        game.isWon() == drewDuplicate)
    {
        std::cerr << "Wynik otwarcia nie zgadza się z kolekcją.\n";
        return 1;
    }

    Game finalGame({second});
    if (!finalGame.restoreProgress({12, 2, {}}) ||
        !finalGame.openPack() || !finalGame.isWon())
    {
        std::cerr << "Zdobycie ostatniej karty powinno kończyć grę.\n";
        return 1;
    }

    finalGame.clickBall();
    if (finalGame.spendGrass(1) || finalGame.buyPack() || finalGame.openPack() ||
        finalGame.getGrass() != 12 || finalGame.getUnopenedPacks() != 1)
    {
        std::cerr << "Po wygranej gra powinna zatrzymać rozgrywkę.\n";
        return 1;
    }

    finalGame.reset();
    if (finalGame.isWon() || finalGame.getGrass() != 0 ||
        finalGame.getUnopenedPacks() != 0 ||
        !finalGame.getProgress().collectedCardIds.empty() ||
        finalGame.getCards().size() != 1)
    {
        std::cerr << "Reset powinien wyczyścić postęp i zachować katalog kart.\n";
        return 1;
    }

    for (int click = 0; click < Game::packPrice; ++click)
    {
        finalGame.clickBall();
    }

    const bool boughtPack = finalGame.buyPack();
    const auto newPack = finalGame.openPack();
    if (!boughtPack || !newPack || newPack->card.getId() != second.getId() ||
        newPack->isDuplicate || !finalGame.isWon() ||
        finalGame.getGrass() != 0 || finalGame.getUnopenedPacks() != 0)
    {
        std::cerr << "Pełna rozgrywka po resecie powinna zakończyć się zwycięstwem.\n";
        return 1;
    }

    return 0;
}
