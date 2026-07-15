#include "Core/Database.hpp"
#include <spdlog/spdlog.h>

void Database::connect() {
    db_config.initialize("database", toml::table{
        {"host", "localhost"},
        {"port", "33060"},
        {"user", "admin"},
        {"password", "admin"}
        }
    );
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
