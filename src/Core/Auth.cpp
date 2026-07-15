#include "Core/Auth.hpp"
#include <cryptopp/sha.h>
#include <cryptopp/filters.h>
#include <cryptopp/hex.h>

void Auth::initialize() {
    config.initialize("auth", toml::table{
        {"secret_key", "server_secret_here"}
        }
    );

    secret_key = config.get("secret_key");
}

std::string Auth::hash_password(const std::string& plain_password) {
    CryptoPP::SHA256 hash;
    std::string digest;
    CryptoPP::StringSource s(plain_password, true,
        new CryptoPP::HashFilter(hash,
            new CryptoPP::HexEncoder(
                new CryptoPP::StringSink(digest)
            )
        )
    );
    return digest;
}

std::string Auth::generate_token(const std::string &username) const {
    jwt::jwt_object obj{jwt::params::algorithm("hs256"), jwt::params::secret(secret_key)};
    obj.add_claim("username", username)
       .add_claim("exp", std::chrono::system_clock::now() + std::chrono::hours(24));
    return obj.signature();
}

std::string Auth::verify_token(const std::string &token) const {
    try {
        auto decoded = jwt::decode(token, jwt::params::algorithms({"hs256"}), jwt::params::secret(secret_key));
        return decoded.payload().get_claim_value<std::string>("username");
    } catch (...) {
        return "";
    }
}
