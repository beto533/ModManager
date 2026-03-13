#ifndef PROFILE_H
#define PROFILE_H

#include <string>
#include <vector>
#include "Mod.h"
#include "Game.h"

using namespace std;

class Profile {
    public:
        Profile(string name, Game game);
        ~Profile();
        Profile(const Profile& other);
        Profile& operator=(const Profile& other) = delete;

        void addMod(Mod newMod); 
        void removeMod(Mod mod);

        vector<Mod> getMods();

        string getName();
        string getGameName();
    private:
        string profileName;
        string jsonName;
        string gameName;

        vector<Mod> modsList;
        
};


#endif