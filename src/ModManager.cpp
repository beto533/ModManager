#include "ModManager.h"

#include <fstream>
#include <stdexcept>
#include <algorithm>
#include <cctype>

using namespace std;
using json = nlohmann::json;

static vector<Mod> readAllModsOrEmpty(const string& path) {
    ifstream in(path);
    if (!in.is_open()) {
        return {}; // missing file => empty storage
    }

    json j;
    in >> j;

    if (!j.is_array()) {
        throw runtime_error("mods.json must be a JSON array");
    }

    // Extra fields in JSON objects are ignored by from_json(Mod&).
    return j.get<vector<Mod>>();
}

static void writeAllMods(const string& path, const vector<Mod>& mods) {
    ofstream out(path);
    if (!out.is_open()) {
        throw runtime_error("Failed to open mods file for writing: " + path);
    }
    json j = mods;
    out << j.dump(4);
}

static string normalizeId(const string& s) {
    string out;
    out.reserve(s.size());

    for (unsigned char c : s) {
        if (isalnum(c)) out.push_back((char)tolower(c));
        else if (c == ' ' || c == '-' || c == '_' || c == '.') out.push_back('-');
    }

    // collapse
    out.erase(unique(out.begin(), out.end(),
                          [](char a, char b){ return a == '-' && b == '-'; }),
              out.end());

    // trim
    while (!out.empty() && out.front() == '-') out.erase(out.begin());
    while (!out.empty() && out.back() == '-') out.pop_back();

    return out;
}

static string makeIdFrom(const Mod& m) {
    // name-version-author
    return normalizeId(m.name + "-" + m.version + "-" + m.author);
}

ModManager::ModManager(const string& modsJsonPath_)
    : modsJsonPath(modsJsonPath_) {}

vector<ModSummary> ModManager::listMods() {
    return loadIndex();
}

Mod ModManager::getMod(const string& modId) {
    return loadById(modId);
}

string ModManager::importMod(const ModSource& modSource) {
    Mod mod = modSource.mod;

    if (mod.id.empty()) {
        mod.id = makeIdFrom(mod);
    }
    if (!mod.isValid()) {
        throw runtime_error("Mod missing required fields (id/name/version/author)");
    }

    // Upsert into JSON storage
    save(mod);
    return mod.id;
}

bool ModManager::removeMod(const string& modId) {
    return deleteById(modId);
}

bool ModManager::updateModMetadata(const string& modId, const ModMetadata& meta) {
    auto mods = readAllModsOrEmpty(modsJsonPath);

    for (auto& m : mods) {
        if (m.id == modId) {
            m.name = meta.name;
            m.version = meta.version;
            m.author = meta.author;

            if (!m.isValid()) {
                throw runtime_error("Updated metadata becomes invalid");
            }

            writeAllMods(modsJsonPath, mods);
            return true;
        }
    }
    return false;
}

vector<ModSummary> ModManager::loadIndex() {
    auto mods = readAllModsOrEmpty(modsJsonPath);

    vector<ModSummary> out;
    out.reserve(mods.size());

    for (const auto& m : mods) {
        out.push_back(ModSummary{m.id, m.name, m.version, m.author});
    }
    return out;
}

Mod ModManager::loadById(const string& modId) {
    auto mods = readAllModsOrEmpty(modsJsonPath);

    for (const auto& m : mods) {
        if (m.id == modId) return m;
    }
    throw runtime_error("Mod not found: " + modId);
}

void ModManager::save(const Mod& mod) {
    auto mods = readAllModsOrEmpty(modsJsonPath);

    // Upsert by id
    for (auto& m : mods) {
        if (m.id == mod.id) {
            m = mod;
            writeAllMods(modsJsonPath, mods);
            return;
        }
    }

    // Optiona
    for (const auto& m : mods) {
        if (m.name == mod.name && m.version == mod.version && m.author == mod.author) {
            throw runtime_error("Mod already exists with same name/version/author");
        }
    }

    mods.push_back(mod);
    writeAllMods(modsJsonPath, mods);
}

bool ModManager::deleteById(const string& modId) {
    auto mods = readAllModsOrEmpty(modsJsonPath);

    const size_t oldSize = mods.size();

    mods.erase(remove_if(mods.begin(), mods.end(),
                              [&](const Mod& m){ return m.id == modId; }),
               mods.end());

    if (mods.size() == oldSize) return false;

    writeAllMods(modsJsonPath, mods);
    return true;
}