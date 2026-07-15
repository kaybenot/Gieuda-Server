#include "Core/GameSocketHandler.hpp"
#include <spdlog/spdlog.h>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

void GameSocketHandler::register_routes(uWS::App& app) {
    app.ws<UserSession>("/game", {
        .open = [](auto *ws) {
            spdlog::trace("New socket connection initialized. Awaiting auth token...");
        },

        .message = [this](auto *ws, std::string_view message, uWS::OpCode opCode) {
            if (auto *session = ws->getUserData(); !session->is_authenticated) {
                try {
                    if (auto auth_msg = json::parse(message); auth_msg.contains("token")) {
                        std::string username = auth.verify_token(auth_msg["token"]);
                        
                        if (!username.empty()) {
                            session->username = username;
                            session->is_authenticated = true;
                            spdlog::info("User {} fully connected to the game server.", username);
                            
                            ws->send(R"({"action": "auth_success"})", uWS::OpCode::TEXT);
                            return;
                        }
                    }
                } catch (...) {}
                
                spdlog::warn("Socket disconnected: Invalid auth token.");
                ws->close();
            }

            // TODO: Handle received packets
        },

        .close = [](auto *ws, int code, std::string_view message) {
            if (auto *session = ws->getUserData(); session->is_authenticated) {
                spdlog::info("User {} disconnected.", session->username);
            } else {
                spdlog::trace("Unauthenticated socket closed.");
            }
        }
    });
}