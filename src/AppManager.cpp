#include "AppManager.h"
#include <stdexcept>

using namespace std;

// constructor
AppManager::AppManager(const string& gamesJsonPath, const string& modsJsonPath)
    : modManager(modsJsonPath),
      gameStorage(gamesJsonPath),
      profileManager(),
      activeGameName(""),
      activeProfileName("") 
{
    string userDB = "data/user.json";


}

bool AppManager::gameExistsByName(const string& gameName) {
    vector<Game> games = gameStorage.getGames();
    for (const Game& g : games) {
        if (g.name == gameName) return true;
    }
    return false;
}

bool AppManager::profileExistsByName(const string& profileName) {
    vector<Profile*> profiles = profileManager.listProfiles();
    for (Profile* p : profiles) {
        if (p != nullptr && p->getName() == profileName) return true;
    }
    return false;
}

// App actions
bool AppManager::deployProfile(const string& profileId) {
    // Actve game and existing profile required
    if (activeGameName.empty()) return false;
    if (!gameExistsByName(activeGameName)) return false;
    if (!profileExistsByName(profileId)) return false;

    try {
        setActiveProfile(profileId);
    } catch (...) {
        return false;
    }

    return true;
}

// Gam
void AppManager::setActiveGame(const string& gameId) {
    if (!gameExistsByName(gameId)) {
        throw runtime_error("Game not found: " + gameId);
    }
    activeGameName = gameId;
}

// Profile
void AppManager::setActiveProfile(const string& profileId) {
    vector<Profile*> profiles = profileManager.listProfiles();

    for (Profile* p : profiles) {
        if (p != nullptr && p->getName() == profileId) {
            profileManager.switchProfile(p);
            activeProfileName = profileId;
            return;
        }
    }

    throw runtime_error("Profile not found: " + profileId);
}

// review and compare with modmanager function
string AppManager::importModAndEnable(const string& profileId, const ModSource& modSource) {
    setActiveProfile(profileId);

    string modId = modManager.importMod(modSource);
    Mod fullMod = modManager.getMod(modId);
    profileManager.addMod(fullMod);

    return modId;
}

// UI functions will pass all the necessary data to the terminal GUI
vector<Game> AppManager::listGames() const {
    return gameStorage.getGames();
}

vector<ModSummary> AppManager::listMods() {
    return modManager.listMods();
}

vector<Profile*> AppManager::listProfiles() {
    return profileManager.listProfiles();
}