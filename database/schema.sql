
PRAGMA foreign_keys = ON;

-- =========================================
-- TABLE: Cards
-- =========================================
CREATE TABLE IF NOT EXISTS Cards (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    name VARCHAR(45) NOT NULL,
    club VARCHAR(45),
    rarity VARCHAR(45),
    rating INTEGER,
    image BLOB
);

-- =========================================
-- TABLE: Packs
-- =========================================
CREATE TABLE IF NOT EXISTS Packs (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    name VARCHAR(40) NOT NULL,
    dropRateCommon INTEGER,
    dropRateRare INTEGER,
    dropRateLegendary INTEGER,
    image BLOB
);

-- =========================================
-- TABLE: Teams
-- =========================================
CREATE TABLE IF NOT EXISTS Teams (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    name VARCHAR(45) NOT NULL,
    playerId INTEGER,

    FOREIGN KEY (playerId)
        REFERENCES Player(id)
        ON DELETE SET NULL
        ON UPDATE CASCADE
);

-- =========================================
-- TABLE: Player
-- =========================================
CREATE TABLE IF NOT EXISTS Player (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    username VARCHAR(45) NOT NULL UNIQUE,
    teamId INTEGER,
    grass INTEGER NOT NULL DEFAULT 0,

    FOREIGN KEY (teamId)
        REFERENCES Teams(id)
        ON DELETE SET NULL
        ON UPDATE CASCADE
);

-- =========================================
-- TABLE: Drops
-- =========================================
CREATE TABLE IF NOT EXISTS Drops (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    dropDate DATE NOT NULL DEFAULT CURRENT_DATE,
    playerId INTEGER NOT NULL,
    cardId INTEGER NOT NULL,
    teamId INTEGER,

    FOREIGN KEY (playerId)
        REFERENCES Player(id)
        ON DELETE CASCADE
        ON UPDATE CASCADE,

    FOREIGN KEY (cardId)
        REFERENCES Cards(id)
        ON DELETE RESTRICT
        ON UPDATE CASCADE,

    FOREIGN KEY (teamId)
        REFERENCES Teams(id)
        ON DELETE SET NULL
        ON UPDATE CASCADE
);

-- =========================================
-- TABLE: PackDrops
-- =========================================
CREATE TABLE IF NOT EXISTS PackDrops (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    dropDate DATE NOT NULL DEFAULT CURRENT_DATE,
    playerId INTEGER NOT NULL,
    packId INTEGER NOT NULL,

    FOREIGN KEY (playerId)
        REFERENCES Player(id)
        ON DELETE CASCADE
        ON UPDATE CASCADE,

    FOREIGN KEY (packId)
        REFERENCES Packs(id)
        ON DELETE RESTRICT
        ON UPDATE CASCADE
);

-- =========================================
-- INDEXES
-- =========================================
CREATE INDEX IF NOT EXISTS idx_player_teamId
    ON Player(teamId);

CREATE INDEX IF NOT EXISTS idx_teams_playerId
    ON Teams(playerId);

CREATE INDEX IF NOT EXISTS idx_drops_playerId
    ON Drops(playerId);

CREATE INDEX IF NOT EXISTS idx_drops_cardId
    ON Drops(cardId);

CREATE INDEX IF NOT EXISTS idx_drops_teamId
    ON Drops(teamId);

CREATE INDEX IF NOT EXISTS idx_packdrops_playerId
    ON PackDrops(playerId);

CREATE INDEX IF NOT EXISTS idx_packdrops_packId
    ON PackDrops(packId);
