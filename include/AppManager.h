#ifndef APPMANAGER_H
#define APPMANAGER_H

#include <string>
#include <vector>

// other classes
#include "ModManager.h"
#include "GameStorage.h"
#include "ProfileManager.h"

using namespace std;

class AppManager {
private:
    ModManager modManager;         // Modmanager
    GameStorage gameStorage;       // Gamestorage
    ProfileManager profileManager; // Profilemanager

    // User selections
    string activeGameName;
    string activeProfileName;

    bool gameExistsByName(const string& gameName);
    bool profileExistsByName(const string& profileName);

public:
    AppManager(const string& gamesJsonPath, const string& modsJsonPath);

    // Some app actions
    bool deployProfile(const string& profileId); // return success/fail
    void setActiveGame(const string& gameId);
    void setActiveProfile(const string& profileId);

    // Import mod and enable it
    string importModAndEnable(const string& profileId, const ModSource& modSource);

    // need a status function and maybe save in log too

    // Accessors to pass data to the UI
    vector<Game> listGames() const;
    vector<ModSummary> listMods();
    vector<Profile*> listProfiles();
};

#endif