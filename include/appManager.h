#ifndef APPMANAGER_H
#define APPMANAGER_H

#include <string>
#include <vector>

// other classes
#include "ModManager.h"
#include "GameStorage.h"
#include "ProfileManager.h"

class AppManager {
private:
    ModManager modManager;         // Modmanager
    GameStorage gameStorage;       // Gamestorage
    ProfileManager profileManager; // Profilemanager

    // User selections
    std::string activeGameName;
    std::string activeProfileName;

    bool gameExistsByName(const std::string& gameName) const;
    bool profileExistsByName(const std::string& profileName) const;

public:
    AppManager(const std::string& gamesJsonPath, const std::string& modsJsonPath);

    // Some app actions
    bool deployProfile(const std::string& profileId); // return success/fail
    void setActiveGame(const std::string& gameId);
    void setActiveProfile(const std::string& profileId);

    // Import mod and enable it
    std::string importModAndEnable(const std::string& profileId, const ModSource& modSource);

    // need a status function and maybe save in log too

    // Accessors to pass data to the UI
    std::vector<Game> listGames() const;
    std::vector<ModSummary> listMods();
    std::vector<Profile*> listProfiles();
};

#endif