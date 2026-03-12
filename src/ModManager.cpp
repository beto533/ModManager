#include "ModManager.h"

#include <iostream>
#include <fstream>
#include <stdexcept>
#include <algorithm>
#include <cctype>

ModManager::ModManager(string globalDB, string game) {
    this->globalDB = globalDB;
    this->game = game;

    std::ifstream globalDBFile(this->globalDB);

    if (!globalDBFile.is_open()) {
        throw std::runtime_error("Error: Could not open the global database file.");
    }

    globalDBFile.close();
}

json ModManager::getGlobalDB() {
    std::ifstream globalDBFile(this->globalDB);

    if (!globalDBFile.is_open()) {
        throw std::runtime_error("Error: Could not open the global database file.");
    }

    json globalDB;
    globalDBFile >> globalDB;
    globalDBFile.close();

    return globalDB;
}

void ModManager::saveGlobalDB(const json& globalDB) {
    std::ofstream globalDBFile(this->globalDB);

    if (!globalDBFile.is_open()) {
        throw std::runtime_error("Error: Could not open the global database file for writing.");
    }

    globalDBFile << globalDB.dump(4);
    globalDBFile.close();
}

void ModManager::listMods() {
    json globalDB = getGlobalDB();

    cout << this->game << " Mods List:" << endl;
    cout << "-----------------" << endl;

    for (const auto& mod : globalDB[this->game]) {
        cout << "Name: " << mod["name"] << endl;
        cout << "Version: " << mod["version"] << endl;
        cout << "Dependencies: ";

        for (const auto& dependencies : mod["dependencies"]) {
            cout << dependencies << " ";
        }

        cout << endl << "-----------------" << endl;
    }
}

void ModManager::addMod(const Mod& mod) {
    if (!mod.isValid()) {
        throw runtime_error("Invalid mod data"); 
    }    

    json globalDB = getGlobalDB();

    cout << globalDB.dump(4) << endl;

    if (!globalDB.contains(this->game)) {
        globalDB[this->game] = json::array();
    }


    cout << globalDB.dump(4) << endl;

    json& game = globalDB[this->game];

    json modJson;
    to_json(modJson, mod);

    for (const auto& existingMod : game) {
        if (mod == existingMod) {
            throw std::runtime_error("Mod already exists in list");
        }
    }

    game.push_back(modJson);

    saveGlobalDB(globalDB);
}

void ModManager::removeMod(const Mod& mod) {
    if (!mod.isValid()) {
        throw runtime_error("Invalid mod data");
    }

    json globalDB = getGlobalDB();
    json& game = globalDB[this->game];

    if (!globalDB.contains(this->game)) {
        throw std::runtime_error("Game not found in global database");
    }

    json modJson;
    to_json(modJson, mod);

    bool modFound = false;

    for (auto mod = game.begin(); mod != game.end();) {
        if (*mod == modJson) {
            mod = game.erase(mod);
            modFound = true;
        }
        
        else {
            ++mod;
        }
    }

    if (!modFound) {
        throw std::runtime_error("Mod not found in list");
    }

    saveGlobalDB(globalDB);
}

int main() {
    cout << "Running ModManager tests..." << endl;

    ModManager manager("testGlobalDB.json", "TestGame");

    json initialDB = manager.getGlobalDB();
    initialDB["TestGame"] = json::array();
    manager.saveGlobalDB(initialDB);

    // Test 1: Add a new valid mod
    Mod mod1({"Test Mod", "1.0.0", {"Dependency1", "Dependency2"}});

    try {
        manager.addMod(mod1);
        cout << "Test 1 Passed: Added Test Mod successfully" << endl;
    }
    
    catch (const exception& e) {
        cout << "Test 1 Failed: " << e.what() << endl;
    }

    // Test 2: Add the same mod again (should fail)
    try {
        manager.addMod(mod1);
        cout << "Test 2 Failed: Duplicate mod added!" << endl;
    }
    
    catch (const exception& e) {
        cout << "Test 2 Passed: " << e.what() << endl;
    }

    // Test 3: Add another mod
    Mod mod2({"New Mod", "1.1.0", {"Dependency3"}});

    try {
        manager.addMod(mod2);
        cout << "Test 3 Passed: Added New Mod successfully" << endl;
    }
    
    catch (const exception& e) {
        cout << "Test 3 Failed: " << e.what() << endl;
    }

    // Test 4: List mods
    cout << "\nListing all mods after addition:" << endl;
    manager.listMods();

    // Test 5: Remove a mod
    try {
        manager.removeMod(mod1);
        cout << "Test 5 Passed: Removed Test Mod successfully" << endl;
    }
    
    catch (const exception& e) {
        cout << "Test 5 Failed: " << e.what() << endl;
    }

    // Test 6: Remove a non-existent mod (should fail)
    try {
        manager.removeMod(mod1);
        cout << "Test 6 Failed: Removed a non-existent mod!" << endl;
    }
    
    catch (const exception& e) {
        cout << "Test 6 Passed: " << e.what() << endl;
    }

    // Test 7: List mods after removal
    cout << "\nListing all mods after removal:" << endl;
    manager.listMods();

    // Test 8: Add an invalid mod (empty version, should throw)
    try {
        Mod invalidMod({"Invalid Mod", "", {}});
        manager.addMod(invalidMod);
        cout << "Test 8 Failed: Added invalid mod!" << endl;
    }
    
    catch (const exception& e) {
        cout << "Test 8 Passed: " << e.what() << endl;
    }

    return 0;
}