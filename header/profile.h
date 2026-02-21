#ifndef PROFILE 
#define PROFILE 

#include <iostream>
#include <fstream>
#include <filesystem>
#include <vector>
#include <string>

#include <nlohmann/json.hpp>

using json = nlohmann::json;
using namespace std;


struct Mod {
    string name = "MOD_NAME";
    string version = "1.00"; 
    vector<string> dependencies;
};



class Profile {
    
    public:
        Profile(string name);
        ~Profile();
        Profile(const Profile& other);
        Profile& operator=(const Profile& other) = delete;

        void addMod(Mod newMod); 
        void removeMod(Mod mod);
    private:
        void loadMods();        

        string readFile();
        void updateFile();
    
        string profileName;
        string jsonName;

        vector<Mod> modsList;
        
};

#endif