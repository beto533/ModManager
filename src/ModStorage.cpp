#include "ModStorage.h"
#include <fstream>
#include <stdexcept>

using std::ifstream;
using std::ofstream;

ModStorage::ModStorage(const string& filename) : filename_(filename) {}

vector<Mod> ModStorage::loadMods() const {
    ifstream file(filename_);

    if (!file.is_open()) {
        return {};
    }

    json j;
    file >> j;

    return j.get<vector<Mod>>();
}

void ModStorage::saveMods(const vector<Mod>& mods) const {
    ofstream file(filename_);

    if (!file.is_open()) {
        throw std::runtime_error("Failed to open mod file for writing");
    }

    json j = mods;
    file << j.dump(4);
}

void ModStorage::registerMod(const Mod& mod) const {
    auto mods = loadMods();

    for (const auto& m : mods) {
        if (m.name == mod.name) {
            throw std::runtime_error("Mod already registered");
        }
    }

    mods.push_back(mod);
    saveMods(mods);
}

