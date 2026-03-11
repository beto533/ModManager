#include "ModManager.h"

#include <iostream>
#include <stdexcept>
#include <algorithm>
#include <cctype>

ModManager::ModManager(vector<Mod> modsList, string modsFilePath) {
    this->modsList = modsList;
    this->modsFilePath = modsFilePath;
}

void ModManager::listMods() {
    for (const auto& mod : modsList) {
        cout << "Name: " << mod.name << ", Version: " << mod.version << ", Dependencies: ";

        for (const auto& dependencies : mod.dependencies) {
            cout << dependencies << " ";
        }

        cout << endl;
    }
}

void ModManager::addMod(const Mod& mod) {
    if (!mod.isValid()) {
        throw runtime_error("Invalid mod data in file"); 
    }
    
    this->modsList.push_back(mod);
}

void ModManager::removeMod(const Mod& mod) {
    if (!mod.isValid()) {
        throw runtime_error("Invalid mod data in file");
    }

    else if (find(modsList.begin(), modsList.end(), mod) == modsList.end()) {
        throw runtime_error("Mod not found in list");
    }

    this->modsList.erase(remove(this->modsList.begin(), this->modsList.end(), mod), this->modsList.end());
}

int main() {
    cout << "Running ModManager tests..." << endl;

    ModManager manager({{"Test Mod", "1.0.0", {"Dependency1", "Dependency2"}}}, "mods.json");
    manager.listMods();

    manager.addMod({"New Mod", "1.1.0", {"Dependency3"}});
    manager.listMods();

    manager.removeMod({"Test Mod", "1.0.0", {"Dependency1", "Dependency2"}});
    manager.listMods();

    // manager.addMod({"Invalid Mod", "", {}}); // Should throw an error
    // manager.removeMod({"Nonexistent Mod", "1.0.0", {"Dependency1"}}); // Should throw an error

    return 0;
}