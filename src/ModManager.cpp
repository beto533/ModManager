#include "ModManager.h"

#include <fstream>
#include <stdexcept>
#include <algorithm>
#include <cctype>

using json = nlohmann::json;

static std::vector<Mod> readAllModsOrEmpty(const std::string& path) {
    std::ifstream in(path);
    if (!in.is_open()) {
        return {}; // missing file => empty storage
    }

    json j;
    in >> j;

    if (!j.is_array()) {
        throw std::runtime_error("mods.json must be a JSON array");
    }

    // Extra fields in JSON objects are ignored by from_json(Mod&).
    return j.get<std::vector<Mod>>();
}

static void writeAllMods(const std::string& path, const std::vector<Mod>& mods) {
    std::ofstream out(path);
    if (!out.is_open()) {
        throw std::runtime_error("Failed to open mods file for writing: " + path);
    }
    json j = mods;
    out << j.dump(4);
}

static std::string normalizeId(const std::string& s) {
    std::string out;
    out.reserve(s.size());

    for (unsigned char c : s) {
        if (std::isalnum(c)) out.push_back((char)std::tolower(c));
        else if (c == ' ' || c == '-' || c == '_' || c == '.') out.push_back('-');
    }

    // collapse
    out.erase(std::unique(out.begin(), out.end(),
                          [](char a, char b){ return a == '-' && b == '-'; }),
              out.end());

    // trim
    while (!out.empty() && out.front() == '-') out.erase(out.begin());
    while (!out.empty() && out.back() == '-') out.pop_back();

    return out;
}

static std::string makeIdFrom(const Mod& m) {
    // name-version-author
    return normalizeId(m.name + "-" + m.version + "-" + m.author);
}

ModManager::ModManager(const std::string& modsJsonPath_)
    : modsJsonPath(modsJsonPath_) {}

std::vector<ModSummary> ModManager::listMods() {
    return loadIndex();
}

Mod ModManager::getMod(const std::string& modId) {
    return loadById(modId);
}

std::string ModManager::importMod(const ModSource& modSource) {
    Mod mod = modSource.mod;

    if (mod.id.empty()) {
        mod.id = makeIdFrom(mod);
    }
    if (!mod.isValid()) {
        throw std::runtime_error("Mod missing required fields (id/name/version/author)");
    }

    // Upsert into JSON storage
    save(mod);
    return mod.id;
}

bool ModManager::removeMod(const std::string& modId) {
    return deleteById(modId);
}

bool ModManager::updateModMetadata(const std::string& modId, const ModMetadata& meta) {
    auto mods = readAllModsOrEmpty(modsJsonPath);

    for (auto& m : mods) {
        if (m.id == modId) {
            m.name = meta.name;
            m.version = meta.version;
            m.author = meta.author;

            if (!m.isValid()) {
                throw std::runtime_error("Updated metadata becomes invalid");
            }

            writeAllMods(modsJsonPath, mods);
            return true;
        }
    }
    return false;
}

std::vector<ModSummary> ModManager::loadIndex() {
    auto mods = readAllModsOrEmpty(modsJsonPath);

    std::vector<ModSummary> out;
    out.reserve(mods.size());

    for (const auto& m : mods) {
        out.push_back(ModSummary{m.id, m.name, m.version, m.author});
    }
    return out;
}

Mod ModManager::loadById(const std::string& modId) {
    auto mods = readAllModsOrEmpty(modsJsonPath);

    for (const auto& m : mods) {
        if (m.id == modId) return m;
    }
    throw std::runtime_error("Mod not found: " + modId);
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
            throw std::runtime_error("Mod already exists with same name/version/author");
        }
    }

    mods.push_back(mod);
<<<<<<< HEAD
    saveMods(mods);
}

int main() {
    ModManager storage("data/mods.json");

    try {
        //registering new random mods
        storage.registerMod({"ModName","GameName", "1.0.0", {"Dependency 1", "Dependency 2"}});
        storage.registerMod({"ModName2","GameName2", "1.1.0", {"Dependency 4"}});
    } catch (const std::exception& e) {
        std::cout << "Note: " << e.what() << std::endl;
    }

    //load mods
    auto mods = storage.loadMods();

    //print mods
    std::cout << "Registered mods:" << std::endl;
    for (const auto& mod : mods) {
        std::cout << "- " << mod.name 
                    << ", " << mod.game
                    << ", (v" << mod.version << ") "
                    << ", Dependencies: "
                    << std::endl;
    }

=======
    writeAllMods(modsJsonPath, mods);
}

bool ModManager::deleteById(const std::string& modId) {
    auto mods = readAllModsOrEmpty(modsJsonPath);

    const std::size_t oldSize = mods.size();

    mods.erase(std::remove_if(mods.begin(), mods.end(),
                              [&](const Mod& m){ return m.id == modId; }),
               mods.end());

    if (mods.size() == oldSize) return false;

    writeAllMods(modsJsonPath, mods);
    return true;
}

int main() {
>>>>>>> master
    return 0;
}