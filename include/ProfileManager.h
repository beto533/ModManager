#ifndef PROFILE_MANAGER
#define PROFILE_MANAGER 

#include <iostream>
#include <fstream>
#include <filesystem>
#include <vector>
#include <string>

#include <nlohmann/json.hpp>

#include <Game.h>

using json = nlohmann::json;
using namespace std;


struct Mod {
    string name = "MOD_NAME";
    string version = "1.00"; 
    vector<string> dependencies;
};

class Profile {
    
    public:
        Profile(string name, Game game);
        ~Profile();
        Profile(const Profile& other);
        Profile& operator=(const Profile& other) = delete;

        void addMod(Mod newMod); 
        void removeMod(Mod mod);

        string getName();
    private:
        string profileName;
        string jsonName;

        vector<Mod> modsList;
        
};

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