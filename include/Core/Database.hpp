#pragma once
#include "Core/Config.hpp"
#include <mysqlx/xdevapi.h>

class Database {
    Config db_config;
    std::unique_ptr<mysqlx::Session> session;

public:
    void connect();
    void disconnect() const;
};
