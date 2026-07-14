#include "Core/Config.hpp"

#include <filesystem>
#include <fstream>

void Config::save() const {
    if (!std::filesystem::is_directory(std::filesystem::current_path().append("config"))) {
        std::filesystem::create_directory("config");
    }

    std::ofstream config_file(std::string("config/" + name + ".toml"));
    if (!config_file.is_open()) {
        throw std::runtime_error("Failed to create config file");
    }
    config_file << table;
    config_file.close();
}

void Config::initialize(const std::string &_name, const toml::table &default_table) {
    name = _name;

    try {
        table = toml::parse_file(std::string("config/" + name + ".toml"));
    }
    catch (const toml::parse_error& error) {
        table = default_table;
        save();
    }
}

std::string& Config::get(const std::string &key) {
    return table[key].ref<std::string>();
}
