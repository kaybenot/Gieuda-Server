#pragma once
#include <toml++/toml.hpp>

class Config {
    toml::table table;
    std::string name;

    void save() const;

public:
    explicit Config(const std::string &name, const toml::table &default_table);

    std::string& get(const std::string &key);
};