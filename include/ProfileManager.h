#ifndef PROFILE_MANAGER
#define PROFILE_MANAGER 

#include <iostream>
#include <fstream>
#include <filesystem>
#include <vector>
#include <string>

#include <nlohmann/json.hpp>

#include <Profile.h>
#include <Game.h>

using json = nlohmann::json;
using namespace std;



class ProfileManager {
    public:
        ProfileManager();
        ~ProfileManager();
        ProfileManager& operator=(const ProfileManager& other) = delete;

        vector<Profile*> listProfiles();

        void createProfile(string name, Game game);
        void switchProfile(Profile *other);
        void deleteProfile();

        void addMod(Mod mod);
        void removeMod(Mod mod);
    private:
        Profile* currentProfile;
        vector<Profile*> profileList;
};

#endif