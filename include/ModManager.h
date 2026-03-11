#ifndef MODMANAGER_H
#define MODMANAGER_H

#include <string>
#include <vector>
#include "Mod.h"

class ModManager {
public:
    ModManager(vector<Mod> modsList, string modsFilePath);      // + ModManager(mod, modsFilePath)

    void listMods();                                            // + listMods()
    void addMod(const Mod& mod);                                // + addMod(mod)
    void removeMod(const Mod& mod);                             // + removeMod(modId)

private:
    vector<Mod> modsList;                                       // - modsList : vector<Mod>
    string modsFilePath;                                        // - modsFilePath : string
};

#endif