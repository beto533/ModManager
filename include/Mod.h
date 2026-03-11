#ifndef MOD_H
#define MOD_H

#include <string>
#include <vector>   
#include <nlohmann/json.hpp>

using namespace std;
using json = nlohmann::json;

struct Mod {
    string id = "";
    string name = "MOD_NAME";
    string version = "1.00";
    string author = "";
    vector<string> dependencies;

    bool isValid() const {
        return !name.empty() && !version.empty();
    }
};

inline void to_json(json& j, const Mod& m) {
    j = json{
        {"id", m.id},
        {"name", m.name},
        {"version", m.version},
        {"author", m.author}
    };
};

inline void from_json(const json& j, Mod& m) {
    j.at("id").get_to(m.id);
    j.at("name").get_to(m.name);
    j.at("version").get_to(m.version);
    j.at("author").get_to(m.author);
}

#endif