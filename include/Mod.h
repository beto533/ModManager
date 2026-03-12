#ifndef MOD_H
#define MOD_H

#include <string>
#include <vector>
#include <../external/json/single_include/nlohmann/json.hpp>

using namespace std;
using json = nlohmann::json;

struct Mod {
    string name;
    string version;
    vector<string> dependencies;

    bool isValid() const {
        return !name.empty() && !version.empty() && !dependencies.empty();
    }
    
    bool operator==(const json& other) const {
        return name == other["name"] && version == other["version"];
    }
};

inline void to_json(json& j, const Mod& mod) {
    j = json{
        {"name", mod.name},
        {"version", mod.version},
        {"dependencies", mod.dependencies}
    };
};

inline void from_json(const json& j, Mod& mod) {
    j.at("name").get_to(mod.name);
    j.at("version").get_to(mod.version);
    j.at("dependencies").get_to(mod.dependencies);
}

#endif