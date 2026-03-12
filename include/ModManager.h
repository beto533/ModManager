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
    ModManager(string globalDB, string game);                   // + ModManager(globalDB, game)

    json getGlobalDB();                                         // + getGlobalDB() : json
    void saveGlobalDB(const json& globalDB);                    // + saveGlobalDB(globalDB)
    void listMods();                                            // + listMods()
    void addMod(const Mod& mod);                                // + addMod(mod)
    void removeMod(const Mod& mod);                             // + removeMod(modId)

private:
    string globalDB;                                            // - globalDB : string
    string game;                                                // - game : string
};

#endif