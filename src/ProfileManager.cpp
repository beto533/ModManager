#include "ProfileManager.h"
#include "Profile.h"

ProfileManager::ProfileManager() {}

ProfileManager::~ProfileManager() {
    // TODO:
}

void ProfileManager::createProfile(string name, Game game) {
    Profile *newProfile = new Profile(name, game);
    profileList.push_back(newProfile);
    currentProfile = newProfile;
}

vector<Profile*> ProfileManager::listProfiles() {
    return profileList;
}

void ProfileManager::switchProfile(Profile *other) {
   assert(other != nullptr && "Tried to switch to Nullptr when trying to change profile");
   currentProfile = other; 
}

void ProfileManager::deleteProfile() {
    if (currentProfile == nullptr) 
        return; 

    for (int i = 0; i < profileList.size(); i++) {
        if (profileList.at(i)->getName() == currentProfile->getName()) {
            profileList.erase(profileList.begin() + i);
        }
    }

    delete currentProfile; 
    currentProfile = nullptr;
}


void ProfileManager::addMod(Mod mod) {
   assert(currentProfile != nullptr && "Tried to add Mod to Nullptr");
   currentProfile->addMod(mod);
}

void ProfileManager::removeMod(Mod mod) {
   assert(currentProfile != nullptr && "Tried to remove Mod to Nullptr");
   currentProfile->removeMod(mod);
}


/*
    PROFILE 
*/




Profile::Profile(string name, Game game) : profileName(name) {
    jsonName = "data/mods_" + name + ".json"; 

    if (!(filesystem::exists(jsonName))) {
        ofstream file(jsonName);
        assert(file.is_open() && "File failed to open when constructing profile.");

        json start;
        start["list"] = json::object();
        start["game"] = game.name;
        file << start.dump(4);
        file.close();
    }
}

Profile::~Profile() {
    filesystem::remove(jsonName);
}

Profile::Profile(const Profile& other) {
    // new name
    // jsonName = "data/mods_" + other. + "_copy.json"; 

    // // new json
    // if (!(filesystem::exists(jsonName))) {
    //     ofstream file(jsonName);
    //     assert(file.is_open() && "File failed to open when constructing profile.");

    //     json start;
    //     start["list"] = json::object();
    //     file << start.dump(4);
    //     file.close();
    // }
}

string Profile::getName() {
    return profileName;
}

void Profile::addMod(Mod newMod) {
    ifstream ifile(jsonName);
    assert(ifile.is_open() && "Input File failed to open when adding mod.");

    json currentList;
    ifile >> currentList;
    ifile.close();

    json entry;
    entry["name"] = newMod.name;
    entry["version"] = newMod.version;
    entry["dependencies"] = {};

    for (string dependency : newMod.dependencies) 
        entry["dependencies"].push_back(dependency);

    currentList["list"][newMod.name] = entry;
    
    ofstream ofile(jsonName, ios::out | ios::trunc);
    assert(ofile.is_open() && "Output File failed to open when adding mod."); 


    ofile << currentList.dump(4);
    ofile.close();

    modsList.push_back(newMod);
}

void Profile::removeMod(Mod mod) {
    fstream ifile(jsonName);
    assert(ifile.is_open() && "Output File failed to open when removing mod."); 
    
    json currentList;
    ifile >> currentList; 
    ifile.close();

    if (currentList["list"].contains(mod.name))
        currentList["list"].erase(mod.name);


    fstream ofile(jsonName, ios::out | ios::trunc);
    assert(ofile.is_open() && "Output File failed to open when removing mod.");  
    
    ofile << currentList.dump(4);
    ofile.close();
    
    for (int i = 0; i < modsList.size(); i++ ) {
        if (mod.name == modsList.at(i).name) {
            modsList.erase(modsList.begin() + i);
        }
    }
}

// int main() {
//     int p;

//     Game Minecraft;
//     Minecraft.name = "Minecraft";
//     Minecraft.version = "1.00";

//     ProfileManager PM;

//     PM.createProfile("Minecraft Cool Mods", Minecraft);
//     PM.createProfile("Minecraft Cooler Mods", Minecraft); 
//     PM.createProfile("Minecraft Bestest Mods", Minecraft); 
    
//     vector<Profile*> list = PM.listProfiles(); 
//     for (Profile* profile : list) {
//         cout << ": " << profile->getName() << endl;
//     } 

//     PM.switchProfile(list.at(0));
//     PM.deleteProfile();
    
//     vector<Profile*> list2 = PM.listProfiles(); 
//     for (Profile* profile : list2) {
//         cout << ":: " << profile->getName() << endl;
//     } 

//     Mod m1;
//     m1.name = "Fire and Movement";



//     return 0;
// }

// int main() {
//     cout << "STARTING PROFILE TEST (Enter anything to move forward; until program exits)" << endl;

//     Profile* currentProfile;

//     vector<string> fake;
//     fake.push_back("speed boost");
//     fake.push_back("jump boost");
//     fake.push_back("fire outfits");

//     Mod m1;
//     m1.name = "Fire and Movement";
//     m1.dependencies = fake;

//     Mod m2;
//     m2.name = "Texture Pack";

//     Profile *p1 = new Profile("ALPHA");
//     p1->addMod(m1);
//     p1->addMod(m2);

    
//     cout << "REMOVE MOD TEST FROM CURRENT PROFILE" << endl;
//     int v;
//     cin >> v;


//     currentProfile = p1;
//     currentProfile->removeMod(m2);

//     cout << "SWITCH PROFILE (ALPHA -> BRAVO)" << endl;
//     cin >> v;

//     Profile *p2 = new Profile("BRAVO");

//     Mod m3;
//     m3.name = "Dog retexture";
//     p2->addMod(m3);

//     currentProfile = p2;
//     currentProfile->addMod(m1);

//     cout << "COPY PROFILE (ALPHA -> CHARLIE)" << endl;
//     cin >> v;
//     Profile p3 = new Profile(p1);


//     cout << "DELETE CURRENT (BRAVO)" << endl;
//     cin >> v; 
    
//     delete currentProfile;
    
//     return 0;
// }