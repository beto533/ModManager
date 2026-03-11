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
    
    bool operator==(const Mod& other) const {
        return name == other.name && version == other.version;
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