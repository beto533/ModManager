#ifndef MODMANAGER_H
#define MODMANAGER_H

#include <string>
#include <vector>
#include "Mod.h"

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