#include "Database.h"
#include <filesystem>
#include <fstream>
#include <sstream>
#include <stdexcept>

Database::Database(const std::string& path): db(nullptr), databasePath(path) {}

Database::~Database()
{
    close();
}

void Database::open()
{
    if (db != nullptr) {
        return;
    }

    std::filesystem::path path(databasePath);

    if (path.has_parent_path()) {
        std::filesystem::create_directories(path.parent_path());
    }

    int result = sqlite3_open(databasePath.c_str(), &db);

    if (result != SQLITE_OK) {
        std::string error = db ? sqlite3_errmsg(db) : "Nie udało się otworzyć bazy danych";

        close();

        throw std::runtime_error("Błąd połączenia z bazą danych: " + error);
    }

    execute("PRAGMA foreign_keys = ON;");
}

void Database::close()
{
    if (db != nullptr) {
        sqlite3_close(db);
        db = nullptr;
    }
}

void Database::execute(const std::string& sql)
{
    if (db == nullptr) {
        throw std::runtime_error("Baza danych nie jest otwarta");
    }

    char* errorMessage = nullptr;

    int result = sqlite3_exec(
        db,
        sql.c_str(),
        nullptr,
        nullptr,
        &errorMessage
    );

    if (result != SQLITE_OK) {
        std::string error = errorMessage ? errorMessage : "Nieznany błąd SQLite";

        sqlite3_free(errorMessage);

        throw std::runtime_error("Błąd wykonania SQL: " + error);
    }
}

void Database::executeFile(const std::string& filePath)
{
    std::ifstream file(filePath);

    if (!file.is_open()) {
        throw std::runtime_error("Nie można otworzyć pliku SQL: " + filePath);
    }

    std::stringstream buffer;
    buffer << file.rdbuf();

    execute(buffer.str());
}

void Database::initialize(const std::string& schemaPath, const std::string& seedPath)
{
    if (db == nullptr) {
        open();
    }

    executeFile(schemaPath);

    if (!seedPath.empty()) {
        executeFile(seedPath);
    }
}

sqlite3* Database::getConnection() const
{
    return db;
}

long long Database::getLastInsertId() const
{
    if (db == nullptr) {
        throw std::runtime_error("Baza danych nie jest otwarta");
    }

    return sqlite3_last_insert_rowid(db);
}

bool Database::isOpen() const
{
    return db != nullptr;
}
