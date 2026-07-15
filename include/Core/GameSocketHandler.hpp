#pragma once
#include "Core/Auth.hpp"
#include "Core/UserSession.hpp"
#include <uwebsockets/App.h>

class GameSocketHandler {
    Auth& auth;

public:
    explicit GameSocketHandler(Auth& a) : auth(a) {}

    void register_routes(uWS::App& app);
};