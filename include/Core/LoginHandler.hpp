#pragma once
#include "Core/Database.hpp"
#include "Core/Auth.hpp"
#include <uwebsockets/App.h>

class LoginHandler {
    Database& database;
    Auth& auth;

public:
    LoginHandler(Database& db, Auth& a) : database(db), auth(a) {}

    void register_routes(uWS::App& app);
};