#include "AppManager.h"

#include <stdexcept>

// constructor
AppManager::AppManager(const std::string& gamesJsonPath, const std::string& modsJsonPath)
    : modManager(modsJsonPath),
      gameStorage(gamesJsonPath),
      profileManager(),
      activeGameName(""),
      activeProfileName("") {}

bool AppManager::gameExistsByName(const std::string& gameName) const {
    std::vector<Game> games = gameStorage.getGames();
    for (const Game& g : games) {
        if (g.name == gameName) return true;
    }
    return false;
}

bool AppManager::profileExistsByName(const std::string& profileName) const {
    std::vector<Profile*> profiles = profileManager.listProfiles();
    for (Profile* p : profiles) {
        if (p != nullptr && p->getName() == profileName) return true;
    }
    return false;
}

// App actions
bool AppManager::deployProfile(const std::string& profileId) {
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
void AppManager::setActiveGame(const std::string& gameId) {
    if (!gameExistsByName(gameId)) {
        throw std::runtime_error("Game not found: " + gameId);
    }
    activeGameName = gameId;
}

// Profile
void AppManager::setActiveProfile(const std::string& profileId) {
    std::vector<Profile*> profiles = profileManager.listProfiles();

    for (Profile* p : profiles) {
        if (p != nullptr && p->getName() == profileId) {
            profileManager.switchProfile(p);
            activeProfileName = profileId;
            return;
        }
    }

    throw std::runtime_error("Profile not found: " + profileId);
}

// review and compare with modmanager function
std::string AppManager::importModAndEnable(const std::string& profileId, const ModSource& modSource) {
    setActiveProfile(profileId);

    std::string modId = modManager.importMod(modSource);
    Mod fullMod = modManager.getMod(modId);
    profileManager.addMod(fullMod);

    return modId;
}

// UI functions will pass all the necessary data to the terminal GUI
std::vector<Game> AppManager::listGames() const {
    return gameStorage.getGames();
}

std::vector<ModSummary> AppManager::listMods() {
    return modManager.listMods();
}

std::vector<Profile*> AppManager::listProfiles() {
    return profileManager.listProfiles();
}