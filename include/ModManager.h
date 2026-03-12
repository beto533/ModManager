#ifndef MODMANAGER_H
#define MODMANAGER_H

#include <string>
#include <vector>
#include <iostream>
#include <fstream>
#include <stdexcept>
#include <algorithm>
#include <cctype>
#include <filesystem>

#include "Mod.h"

using namespace std;

class ModManager {
public:
    ModManager(string globalDB);                                // + ModManager(globalDB)

    json getGlobalDB();                                         // + getGlobalDB() : json
    void saveGlobalDB(const json& globalDB);                    // + saveGlobalDB(globalDB)
    vector<Mod> listMods();                                            // + listMods()
    void addMod(const Mod& mod);                                // + addMod(mod)
    void removeMod(const Mod& mod);                             // + removeMod(modId)
    void changeGame(const string gameName);

private:
    string globalDB;                                            // - globalDB : string
    string game;                                                // - game : string
};

#endif