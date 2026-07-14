#include "Core/Database.hpp"
#include <spdlog/spdlog.h>

Database::Database() : session(nullptr) {
}
Database::~Database() {
    if (session == nullptr) {
        return;
    }

    session->close();
    delete session;
}

void Database::initialize() {
    db_config.initialize("database", toml::table{
        {"host", "localhost"},
        {"port", "33060"},
        {"user", "admin"},
        {"password", "admin"}
        }
    );
    spdlog::debug("Loaded database config.");

    try {
        session = new mysqlx::Session(
        mysqlx::SessionOption::USER, db_config.get("user"),
        mysqlx::SessionOption::PWD, db_config.get("password"),
        mysqlx::SessionOption::HOST, db_config.get("host"),
        mysqlx::SessionOption::PORT, db_config.get("port")
    );
        spdlog::debug("Connected to database.");
    }
    catch (const mysqlx::Error& error) {
        spdlog::error("Failed to connect to database: {}", error.what());
    }
}
