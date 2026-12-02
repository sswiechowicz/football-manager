#include "Card.h"

Card::Card(int id, const std::string& playerName, const std::string& club,
           Rarity rarity, int rating, const std::string& imagePath)
    : id(id), playerName(playerName), club(club), rarity(rarity),
      rating(rating), imagePath(imagePath)
{
}

int Card::getId() const
{
    return id;
}

const std::string& Card::getPlayerName() const
{
    return playerName;
}

const std::string& Card::getClub() const
{
    return club;
}

Rarity Card::getRarity() const
{
    return rarity;
}

int Card::getRating() const
{
    return rating;
}

const std::string& Card::getImagePath() const
{
    return imagePath;
}
