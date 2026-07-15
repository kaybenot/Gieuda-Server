#pragma once
#include <string>

struct UserSession {
    std::string username;
    bool is_authenticated = false;
};