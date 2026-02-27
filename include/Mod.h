#ifndef MOD_H
#define MOD_H

#include <string>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

struct Mod {
    std::string id;
    std::string name;
    std::string version;
    std::string author;

    bool isValid() const {
        return !id.empty() && !name.empty() && !version.empty() && !author.empty();
    }
};

inline void to_json(json& j, const Mod& m) {
    j = json{
        {"name", m.name},
        {"game", m.game},
        {"version", m.version},
        {"dependencies", m.dependencies}
    };
};

inline void from_json(const json& j, Mod& m) {
    j.at("name").get_to(m.name);
    j.at("game").get_to(m.game);
    j.at("version").get_to(m.version);
    j.at("dependencies").get_to(m.dependencies);
}

#endif