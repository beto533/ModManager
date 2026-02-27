#ifndef MODMANAGER_H
#define MODMANAGER_H

#include <string>
#include <vector>
#include "Mod.h"

struct ModSummary {
    std::string id;
    std::string name;
    std::string version;
    std::string author;
};

struct ModMetadata {
    std::string name;
    std::string version;
    std::string author;
};

struct ModSource {
    Mod mod; // pretend
};

class ModManager {
private:
    std::string modsJsonPath; /// modsJsonPath : string

public:
    explicit ModManager(const std::string& modsJsonPath);

    std::vector<ModSummary> listMods();                           // + listMods()
    Mod getMod(const std::string& modId);                         // + getMod(modId)
    std::string importMod(const ModSource& modSource);            // + importMod(modSource)
    bool removeMod(const std::string& modId);                     // + removeMod(modId)
    bool updateModMetadata(const std::string& modId, const ModMetadata& meta); // + updateModMetadata(...)

private:
    std::vector<ModSummary> loadIndex();          // - loadIndex()
    Mod loadById(const std::string& modId);       // - loadById(modId)
    void save(const Mod& mod);                    // - save(mod)
    bool deleteById(const std::string& modId);    // - deleteById(modId)
};

#endif
