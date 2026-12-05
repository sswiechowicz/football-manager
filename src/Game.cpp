#include "Game.h"

#include <algorithm>
#include <array>
#include <limits>
#include <stdexcept>
#include <unordered_set>
#include <utility>

Game::Game(std::vector<Card> cards)
    : cards(std::move(cards))
{
    std::unordered_set<int> ids;
    for (const Card& card : this->cards)
    {
        switch (card.getRarity())
        {
            case Rarity::Common:
            case Rarity::Rare:
            case Rarity::Legendary:
                break;
            default:
                throw std::invalid_argument("Nieprawidłowa rzadkość karty.");
        }

        if (!ids.insert(card.getId()).second)
        {
            throw std::invalid_argument("Identyfikatory kart muszą być unikalne.");
        }
    }
}

void Game::clickBall()
{
    if (!isWon() && progress.grass < std::numeric_limits<int>::max())
    {
        ++progress.grass;
    }
}

bool Game::spendGrass(int amount)
{
    if (isWon() || amount <= 0 || amount > progress.grass)
    {
        return false;
    }

    progress.grass -= amount;
    return true;
}

bool Game::buyPack()
{
    if (progress.unopenedPacks == std::numeric_limits<int>::max() ||
        !spendGrass(packPrice))
    {
        return false;
    }

    ++progress.unopenedPacks;
    return true;
}

std::optional<PackResult> Game::openPack()
{
    if (progress.unopenedPacks == 0 || cards.empty() || isWon())
    {
        return std::nullopt;
    }

    // Kolejność grup i wag wynika z kolejności wartości w Rarity.
    std::array<std::vector<const Card*>, 3> cardsByRarity;
    for (const Card& card : cards)
    {
        cardsByRarity[static_cast<std::size_t>(card.getRarity())].push_back(&card);
    }

    std::array<int, 3> weights{70, 25, 5};
    for (std::size_t i = 0; i < weights.size(); ++i)
    {
        if (cardsByRarity[i].empty())
        {
            weights[i] = 0;
        }
    }

    std::discrete_distribution<std::size_t> drawRarity(weights.begin(), weights.end());
    const auto& group = cardsByRarity[drawRarity(randomEngine)];
    std::uniform_int_distribution<std::size_t> drawCard(0, group.size() - 1);
    const Card& card = *group[drawCard(randomEngine)];

    auto& collected = progress.collectedCardIds;
    const bool isDuplicate = std::find(collected.begin(), collected.end(), card.getId())
                             != collected.end();
    PackResult result{card, isDuplicate};
    if (!isDuplicate)
    {
        collected.push_back(card.getId());
    }

    --progress.unopenedPacks;
    return result;
}

bool Game::isWon() const
{
    return !cards.empty() && progress.collectedCardIds.size() == cards.size();
}

void Game::reset()
{
    progress = GameProgress{};
}

int Game::getGrass() const
{
    return progress.grass;
}

int Game::getUnopenedPacks() const
{
    return progress.unopenedPacks;
}

const std::vector<Card>& Game::getCards() const
{
    return cards;
}

GameProgress Game::getProgress() const
{
    return progress;
}

bool Game::restoreProgress(GameProgress savedProgress)
{
    if (savedProgress.grass < 0 || savedProgress.unopenedPacks < 0)
    {
        return false;
    }

    std::unordered_set<int> ids;
    for (const Card& card : cards)
    {
        ids.insert(card.getId());
    }

    for (int id : savedProgress.collectedCardIds)
    {
        if (ids.erase(id) == 0)
        {
            return false;
        }
    }

    progress = std::move(savedProgress);
    return true;
}
