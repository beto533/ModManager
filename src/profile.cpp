#include "profile.h"

Profile::Profile(string name) : profileName(name) {
    jsonName = "data/mods_" + name + ".json"; 

    if (!(filesystem::exists(jsonName))) {
        ofstream file(jsonName);
        assert(file.is_open() && "File failed to open when constructing profile.");

        json start;
        start["list"] = json::object();
        file << start.dump(4);
        file.close();
    }
}

Profile::~Profile() {
    // delete vector of mods
    // delete json
    // delete file;
}

Profile::Profile(const Profile& other) {
    // new name
    // new json
}

void Profile::loadMods() {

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

int main() {
    cout << "STARTING PROFILE TEST" << endl;

    vector<string> fake;
    fake.push_back("mod1");
    fake.push_back("mod2");
    fake.push_back("mod3");

    Mod m1;
    m1.dependencies = fake;

    Mod m2;
    m2.name = "Minecraft";
    m2.dependencies = fake;

    Profile p("ALPHA");
    p.addMod(m1);
    p.addMod(m2);

    int v;
    cin >> v; 


    p.removeMod(m2);
    
    return 0;
}