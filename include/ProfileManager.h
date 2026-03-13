#ifndef PROFILE_MANAGER_H
#define PROFILE_MANAGER_H

#include <iostream>
#include <fstream>
#include <filesystem>
#include <vector>
#include <string>
#include <cassert>

#include <nlohmann/json.hpp>

#include "Game.h"
#include "Profile.h"

using namespace std;
using json = nlohmann::json;

class ProfileManager {
    public:
        ProfileManager(string userDb);
        ~ProfileManager();
        ProfileManager& operator=(const ProfileManager& other) = delete;

        vector<Profile*> listProfiles();
        vector<Profile*> listProfilesByGameName(string gameName);

        Profile* createProfile(string name, Game game);
        void switchProfile(Profile *other);
        void deleteProfile();

        void addMod(Mod mod);
        void removeMod(Mod mod);
    private:
        void updateDatabase();
        Profile* currentProfile;
        vector<Profile*> profileList;

        string userDB;
};

#endif