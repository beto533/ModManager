#include "ModStorage.h"
#include <iostream>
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

int main() {
    ModStorage storage("../data/mods.json");

    try {
        //registering new random mods
        storage.registerMod({"game1","Game 1", "1.0.0", "Developer 1"});
        storage.registerMod({"game2","Game 2", "1.1.0", "Developer 2"});
    } catch (const std::exception& e) {
        std::cout << "Note: " << e.what() << std::endl;
    }

    //load mods
    auto mods = storage.loadMods();

    //print mods
    std::cout << "Registered mods:" << std::endl;
    for (const auto& mod : mods) {
        std::cout << "- " << mod.name << " (v" << mod.version << ")" << std::endl;
    }

    return 0;
}