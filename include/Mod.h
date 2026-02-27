#ifndef MOD_H
#define MOD_H

#include <string>
#include <vector>
#include <../external/json/single_include/nlohmann/json.hpp>

using json = nlohmann::json;

struct Mod {
    std::string name;
    std::string version;
    std::vector<std::string> dependencies;

    bool isValid() const {
        return !name.empty() && !version.empty() && !dependencies.empty();
    }
};

inline void to_json(json& j, const Mod& m) {
    j = json{
        {"name", m.name},
        {"version", m.version},
        {"dependencies", m.dependencies}
    };
};

inline void from_json(const json& j, Mod& m) {
    j.at("name").get_to(m.name);
    j.at("version").get_to(m.version);
    j.at("dependencies").get_to(m.dependencies);
}

#endif