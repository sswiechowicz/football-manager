
PRAGMA foreign_keys = ON;

BEGIN TRANSACTION;

-- =========================================
-- CARDS
-- =========================================
INSERT OR IGNORE INTO Cards
    (id, name, club, rarity, rating)
VALUES
    (1, 'Player Card 1', 'Real Madrid', 'Common', 75),
    (2, 'Player Card 2', 'FC Barcelona', 'Rare', 85),
    (3, 'Player Card 3', 'Manchester City', 'Legendary', 95);

-- =========================================
-- PACKS
-- =========================================
INSERT OR IGNORE INTO Packs
    (id, name, dropRateCommon, dropRateRare, dropRateLegendary)
VALUES
    (1, 'Basic Pack', 80, 18, 2),
    (2, 'Premium Pack', 50, 35, 15);

-- =========================================
-- TEAMS
-- =========================================
INSERT OR IGNORE INTO Teams
    (id, name, playerId)
VALUES
    (1, 'My Team', NULL);

-- =========================================
-- PLAYERS
-- =========================================
INSERT OR IGNORE INTO Player
    (id, username, teamId, grass)
VALUES
    (1, 'TestPlayer', 1, 1000);

-- Complete circular relationship
UPDATE Teams
SET playerId = 1
WHERE id = 1;

-- =========================================
-- DROPS
-- =========================================
INSERT OR IGNORE INTO Drops
    (id, dropDate, playerId, cardId, teamId)
VALUES
    (1, '2026-12-21', 1, 1, 1),
    (2, '2026-12-21', 1, 2, 1);

-- =========================================
-- PACK DROPS
-- =========================================
INSERT OR IGNORE INTO PackDrops
    (id, dropDate, playerId, packId)
VALUES
    (1, '2026-12-21', 1, 1),
    (2, '2026-12-21', 1, 2);

COMMIT;
