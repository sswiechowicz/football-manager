#ifndef CARD_H
#define CARD_H

#include <string>

enum class Rarity
{
    Common,
    Rare,
    Legendary
};

class Card
{
public:
    Card(int id, const std::string& playerName, const std::string& club,
         Rarity rarity, int rating, const std::string& imagePath);

    int getId() const;
    const std::string& getPlayerName() const;
    const std::string& getClub() const;
    Rarity getRarity() const;
    int getRating() const;
    const std::string& getImagePath() const;

private:
    int id;
    std::string playerName;
    std::string club;
    Rarity rarity;
    int rating;
    std::string imagePath;
};

#endif
