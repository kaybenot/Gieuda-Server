#include "Core/Config.hpp"
#include <iostream>

Config db_config("database", toml::table{
    {"host", "localhost"},
    {"port", "13009"},
    {"user", "admin"},
    {"password", "admin"}
});

int main() {
    std::cout << db_config.get("host") << std::endl;
    return 0;
}