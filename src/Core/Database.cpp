#include "Core/Database.hpp"
#include <spdlog/spdlog.h>

void Database::connect() {
    db_config.initialize("database", toml::table{
        {"host", "localhost"},
        {"port", "33060"},
        {"user", "admin"},
        {"password", "admin"}
    });
    spdlog::info("Loaded database config.");

    try {
        session = std::make_unique<mysqlx::Session>(
            mysqlx::SessionOption::USER, db_config.get("user"),
            mysqlx::SessionOption::PWD, db_config.get("password"),
            mysqlx::SessionOption::HOST, db_config.get("host"),
            mysqlx::SessionOption::PORT, db_config.get("port")
        );
        spdlog::info("Connected to database.");
    }
    catch (const mysqlx::Error& error) {
        spdlog::error("Failed to connect to database: {}", error.what());
    }
}

void Database::disconnect() const {
    if (session != nullptr) {
        session->close();
    }
}

std::optional<std::string> Database::get_user_password_hash(const std::string& username) const {
    if (!session) return std::nullopt;

    try {
        mysqlx::Schema db = session->getSchema("game_db");
        mysqlx::Table users = db.getTable("Users");

        mysqlx::RowResult result = users.select("password_hash")
                                        .where("username = :user")
                                        .bind("user", username)
                                        .execute();

        if (mysqlx::Row row = result.fetchOne()) {
            return row[0].get<std::string>();
        }
    } catch (const mysqlx::Error& error) {
        spdlog::error("Database query error: {}", error.what());
    }
    return std::nullopt;
}

bool Database::create_user(const std::string& username, const std::string& password_hash) const {
    if (!session) {
        return false;
    }

    try {
        mysqlx::Schema db = session->getSchema("game_db");
        mysqlx::Table users = db.getTable("Users");

        users.insert("username", "password_hash")
             .values(username, password_hash)
             .execute();

        return true;
    } catch (const mysqlx::Error&) {
        spdlog::warn("Registration failed for {}. User might already exist.", username);
        return false;
    }
}