#include "ModManager.h"

ModManager::ModManager(string globalDB) {
    this->globalDB = globalDB;

    if (!(filesystem::exists(this->globalDB))) {
        ofstream globalDBFile(this->globalDB);
        if (!globalDBFile.is_open()) {
            throw runtime_error("Error: Could not open the global database file in ModManager constructor.");
        }

        json start;
        start = json::object();
        globalDBFile << start.dump(4);
        globalDBFile.close();

    }
}

json ModManager::getGlobalDB() {
    ifstream globalDBFile(this->globalDB);

    if (!globalDBFile.is_open()) {
        throw runtime_error("Error: Could not open the global database file.");
    }

    json globalDB;
    globalDBFile >> globalDB;
    globalDBFile.close();

    return globalDB;
}

void ModManager::saveGlobalDB(const json& globalDB) {
    ofstream globalDBFile(this->globalDB);

    if (!globalDBFile.is_open()) {
        throw runtime_error("Error: Could not open the global database file for writing.");
    }

    globalDBFile << globalDB.dump(4);
    globalDBFile.close();
}

vector<Mod> ModManager::listMods() {
    json globalDB = getGlobalDB();

    // cout << this->game << " Mods List:" << endl;
    // cout << "-----------------" << endl;
    vector<Mod> modsList;
    for (const auto& mod : globalDB[this->game]) {
        // cout << "Name: " << mod["name"] << endl;
        // cout << "Version: " << mod["version"] << endl;
        // cout << "Dependencies: ";

        // for (const auto& dependencies : mod["dependencies"]) {
        //     cout << dependencies << " ";
        // }

        // cout << endl << "-----------------" << endl;

        modsList.push_back(mod);

    }

    return modsList;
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
            throw runtime_error("Mod already exists in list");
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
        throw runtime_error("Game not found in global database");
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
        throw runtime_error("Mod not found in list");
    }

    saveGlobalDB(globalDB);
}

void ModManager::changeGame(const string gameName) {
    this->game = gameName;
}