#pragma once
#include "Core/Config.hpp"
#include <string>
#include <jwt/jwt.hpp>

class Auth {
    Config config;
    std::string secret_key;

public:
    void initialize();

    static std::string hash_password(const std::string& plain_password);
    std::string generate_token(const std::string& username) const;
    std::string verify_token(const std::string& token) const;
};