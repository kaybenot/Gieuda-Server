#pragma once
#include "Core/Config.hpp"
#include <mysqlx/xdevapi.h>

class Database {
    Config db_config;
    mysqlx::Session* session;

public:
    Database();
    ~Database();

    void initialize();
};
