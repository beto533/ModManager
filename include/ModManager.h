#ifndef MODMANAGER_H
#define MODMANAGER_H

#include <string>
#include <vector>
#include "Mod.h"

using namespace std;

struct ModSummary {
    string id;
    string name;
    string version;
    string author;
};

struct ModMetadata {
    string name;
    string version;
    string author;
};

struct ModSource {
    Mod mod; // pretend
};

class ModManager {
private:
    string modsJsonPath; /// modsJsonPath : string

public:
    explicit ModManager(const string& modsJsonPath);

    vector<ModSummary> listMods();                           // + listMods()
    Mod getMod(const string& modId);                         // + getMod(modId)
    string importMod(const ModSource& modSource);            // + importMod(modSource)
    bool removeMod(const string& modId);                     // + removeMod(modId)
    bool updateModMetadata(const string& modId, const ModMetadata& meta); // + updateModMetadata(...)

private:
    vector<ModSummary> loadIndex();          // - loadIndex()
    Mod loadById(const string& modId);       // - loadById(modId)
    void save(const Mod& mod);                    // - save(mod)
    bool deleteById(const string& modId);    // - deleteById(modId)
};

#endif