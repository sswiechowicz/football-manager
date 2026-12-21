
#pragma once
#include <sqlite3.h>
#include <string>

class Database {
public:
    explicit Database(const std::string& databasePath = "database/FMbase.db");

    ~Database();

    Database(const Database&) = delete;
    Database& operator=(const Database&) = delete;

    void open();

    void close();

    void execute(const std::string& sql);

    void initialize(
        const std::string& schemaPath = "database/schema.sql",
        const std::string& seedPath = ""
    );

    sqlite3* getConnection() const;

    long long getLastInsertId() const;

    bool isOpen() const;

private:
    sqlite3* db;
    std::string databasePath;

    void executeFile(const std::string& filePath);
};
