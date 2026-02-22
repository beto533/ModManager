#ifndef GAME_H
#define GAME_H

#include <string>
#include <vector>
#include <nlohmann/json.hpp>

using std::string;
using std::vector;
using json = nlohmann::json;

struct Game {
    string name;
    string version;
};

inline void to_json(json& j, const Game& g) {
    j = json{
        {"name", g.name},
        {"version", g.version}
    };
}

inline void from_json(const json& j, Game& g) {
    j.at("name").get_to(g.name);
    j.at("version").get_to(g.version);
}

#endif