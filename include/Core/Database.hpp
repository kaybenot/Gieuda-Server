#pragma once
#include "Core/Config.hpp"
#include <mysqlx/xdevapi.h>
#include <optional>
#include <string>

class Database {
    Config db_config;
    std::unique_ptr<mysqlx::Session> session;

public:
    void connect();
    void disconnect() const;

    std::optional<std::string> get_user_password_hash(const std::string& username) const;
    bool create_user(const std::string& username, const std::string& password_hash) const;
};