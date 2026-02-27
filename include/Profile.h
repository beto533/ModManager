#ifndef PROFILE
#define PROFILE

#include "ProfileManager.h"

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


#endif