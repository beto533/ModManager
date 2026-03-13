#include "ProfileManager.h"
#include "Profile.h"

using namespace std;

ProfileManager::ProfileManager(string userDb) : userDB(userDb) {
    if ((filesystem::exists(userDB))) {
        ifstream file(userDB);

        json content; 
        file >> content;

        file.close();

        for (auto& game_entry : content["games"].items()) {
            string game_name = game_entry.key();
            Game game = {game_name, ""};

            for (const auto& profile_name : game_entry.value()["profiles"]) {
                Profile* new_profile = new Profile(profile_name, game);
                profileList.push_back(new_profile);
            }
        }
    } else {
        assert("MAKE YOUR USER DB");
    }
}

ProfileManager::~ProfileManager() {
    // TODO:
}

Profile* ProfileManager::createProfile(string name, Game game) {
    Profile *newProfile = new Profile(name, game);
    profileList.push_back(newProfile);
    currentProfile = newProfile;
    updateDatabase();
    return newProfile;
}

vector<Profile*> ProfileManager::listProfiles() {
    return profileList;
}

vector<Profile*> ProfileManager::listProfilesByGameName(string gameName) {
    vector<Profile*> listByGame;

    for (Profile* p : profileList) {
        if (p->getGameName() == gameName) {
            listByGame.push_back(p);
        }
    }

    assert(!listByGame.empty() && "Game doesn't exist in profiles when trying to list profiles by game name");

    return listByGame;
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
    updateDatabase();
}


void ProfileManager::addMod(Mod mod) {
   assert(currentProfile != nullptr && "Tried to add Mod to Nullptr");
   currentProfile->addMod(mod);
}

void ProfileManager::removeMod(Mod mod) {
   assert(currentProfile != nullptr && "Tried to remove Mod to Nullptr");
   currentProfile->removeMod(mod);
}

void ProfileManager::updateDatabase() {
    json new_db;
    for (Profile* p : profileList) {
        new_db["games"][p->getGameName()]["profiles"].push_back(p->getName());
    }

    ofstream file(userDB);
    file << new_db.dump(4);
    file.close();
}

/*
    PROFILE 
*/

Profile::Profile(string name, Game game) : profileName(name), gameName(game.name) {
    jsonName = "data/profiles/" + gameName + "::" + name + ".json"; 

    if (!(filesystem::exists(jsonName))) {
        ofstream file(jsonName);
        assert(file.is_open() && "File failed to open when constructing profile.");

        json start;
        start["list"] = json::object();
        start["game"] = game.name;
        file << start.dump(4);
        file.close();
    } else {
        ifstream file(jsonName);
        assert(file.is_open() && "File failed to open when constructing profile.");
        json data;
        file >> data;
        file.close();

        if (data.contains("list")) {
            for (auto& mod_json : data["list"].items()) {
                Mod mod;
                from_json(mod_json.value(), mod);
                modsList.push_back(mod);
            }
        }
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
    
    modsList.erase(std::remove_if(modsList.begin(), modsList.end(), [&](const Mod& m) {
        return m.name == mod.name;
    }), modsList.end());
}

string Profile::getGameName() {
    return gameName;
}

vector<Mod> Profile::getMods() {
    return modsList;
}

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