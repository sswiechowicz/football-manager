#include "Card.h"

#include <iostream>

int main()
{
    const Card card(7, "Jan Kowalski", "FC Przykład", Rarity::Rare, 82,
                    "assets/jan-kowalski.png");

    if (card.getId() != 7 ||
        card.getPlayerName() != "Jan Kowalski" ||
        card.getClub() != "FC Przykład" ||
        card.getRarity() != Rarity::Rare ||
        card.getRating() != 82 ||
        card.getImagePath() != "assets/jan-kowalski.png")
    {
        std::cerr << "Dane karty różnią się od danych przekazanych do konstruktora.\n";
        return 1;
    }

    return 0;
}
