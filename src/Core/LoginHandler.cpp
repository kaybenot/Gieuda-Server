#include "Core/LoginHandler.hpp"
#include <spdlog/spdlog.h>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

void LoginHandler::register_routes(uWS::App& app) {
    app.options("/*", [](auto *res, auto *) {
        res->writeHeader("Access-Control-Allow-Origin", "*");
        res->writeHeader("Access-Control-Allow-Methods", "POST, GET, OPTIONS");
        res->writeHeader("Access-Control-Allow-Headers", "Content-Type");
        res->end();
    });

    app.post("/login", [this](auto *res, auto *) {
        res->onAborted([]() {});
        res->onData([this, res, buffer = std::string()](const std::string_view data, const bool isLast) mutable {
            buffer.append(data.data(), data.length());
            if (isLast) {
                try {
                    auto json_body = json::parse(buffer);
                    const std::string user = json_body.at("username");
                    const std::string pass = json_body.at("password");

                    if (const auto db_hash = database.get_user_password_hash(user);
                        db_hash && auth.hash_password(pass) == db_hash.value()) {
                        const json response = {
                            {"status", "success"},
                            {"token", auth.generate_token(user)}
                        };
                        res->writeHeader("Access-Control-Allow-Origin", "*");
                        res->end(response.dump());
                        spdlog::info("User {} successfully generated token.", user);
                    } else {
                        res->writeStatus("401 Unauthorized")
                           ->writeHeader("Access-Control-Allow-Origin", "*")
                           ->end(R"({"status": "error", "message": "Invalid credentials"})");
                    }
                } catch (...) {
                    res->writeStatus("400 Bad Request")
                       ->writeHeader("Access-Control-Allow-Origin", "*")
                       ->end(R"({"status": "error", "message": "Malformed JSON"})");
                }
            }
        });
    });

    app.post("/register", [this](auto *res, auto *) {
        res->onAborted([] {});

        res->onData([this, res, buffer = std::string()](const std::string_view data, const bool isLast) mutable {
            buffer.append(data.data(), data.length());

            if (isLast) {
                try {
                    auto json_body = json::parse(buffer);
                    const std::string user = json_body.at("username");
                    const std::string pass = json_body.at("password");

                    if (user.length() < 3 || pass.length() < 3) {
                        res->writeStatus("400 Bad Request")
                           ->writeHeader("Access-Control-Allow-Origin", "*")
                           ->end(R"({"status": "error", "message": "Username and password must be at least 3 characters long"})");
                        return;
                    }

                    if (const std::string hashed_pass = auth.hash_password(pass); database.create_user(user, hashed_pass)) {
                        spdlog::info("New user registered: {}", user);
                        res->writeHeader("Access-Control-Allow-Origin", "*")
                           ->end(R"({"status": "success", "message": "User registered successfully"})");
                    } else {
                        res->writeStatus("409 Conflict")
                           ->writeHeader("Access-Control-Allow-Origin", "*")
                           ->end(R"({"status": "error", "message": "Username already exists"})");
                    }
                } catch (...) {
                    res->writeStatus("400 Bad Request")
                       ->writeHeader("Access-Control-Allow-Origin", "*")
                       ->end(R"({"status": "error", "message": "Malformed JSON or missing fields"})");
                }
            }
        });
    });
}