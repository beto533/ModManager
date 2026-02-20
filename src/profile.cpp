#include "../header/profile.h"

Profile::Profile(string name) : profileName(name) {
    jsonName = "mods_" + name + ".json"; 

    ofstream file(jsonName);
    assert(file.is_open() && "File failed to open when constructing profile.");

    json start;
    start["list"] = json::array();

    file << start.dump(4);

    file.close();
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
    // TODO check for duplicates
    fstream file(jsonName);
    assert(file.is_open() && "File failed to open when adding mod.");

    json currentList;
    file >> currentList;

    json entry;
    entry["name"] = newMod.name;
    entry["version"] = newMod.version;
    entry["dependencies"] = {};

    for (string dependency : newMod.dependencies) {
        entry["dependencies"].push_back(dependency);
    }

    currentList["list"].push_back(entry);

    file.clear();
    file.seekp(ios::beg);
    file << currentList.dump(4);
    file.close();
    // modsList.push_back(newMod);

    // string q = "\"";
    // string t = "\t";
    // string n = "\n";

    // // Name 
    // // Version
    // // Dependencies List
    // string jsonEntry = q + newMod.name + q + ": {" + n;
    // jsonEntry += t + q + "Version" + q +  ": " + q + newMod.version + q + n;
    // jsonEntry += t + q + "Dependencies" + q +  ": [" + n;

    // // TODO: check for dependencies size
    // for (string dependency : newMod.dependencies) {
    //     jsonEntry += t + t + q + dependency + q + "," + n;
    // }

    // jsonEntry += t + "]" + n;

    // jsonEntry += "}" + n;



    // printf("%s", jsonEntry.c_str());
}



void Profile::removeMod(Mod mod) {
    
}

int main() {
    vector<string> fake;
    fake.push_back("mod1");
    fake.push_back("mod2");
    fake.push_back("mod3");

    Mod m;
    m.dependencies = fake;

    Profile p("ALPHA");
    p.addMod(m);
    p.addMod(m);
    
    return 0;
}