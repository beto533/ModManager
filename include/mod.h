#ifndef MOD_H
#define MOD_H

#include <string>
#include <vector>
#include <nlohmann/json.hpp>

using std::vector;
using std::string;
using json = nlohmann::json;

struct Mod {
    string name;
    string game;
    string version;
    vector<string> dependencies;
};

inline void to_json(json& j, const Mod& m) {
    j = json {
        {"name", m.name},
        {"game", m.game},
        {"version", m.version},
        {"dependencies", m.dependencies}
    };
}

inline void from_json(const json& j, Mod& m) {
    j.at("name").get_to(m.name);
    j.at("game").get_to(m.game);
    j.at("version").get_to(m.version);
    j.at("dependencies").get_to(m.dependencies);
}

#endif