#include <iostream>
#include <fstream>
#include <filesystem>
#include <nlohmann/json.hpp>

using json = nlohmann::json;
using namespace std;

void initialize_games_db() {
    string filename = "data/gamesDB.json";
    if (!filesystem::exists(filename)) {
        cout << "Creating " << filename << "..." << endl;
        json games_data = json::parse(R"JSON([
            {
                "name": "Skyrim",
                "version": "1.0.0"
            },
            {
                "name": "Minecraft",
                "version": "1.20.1"
            },
            {
                "name": "Stardew Valley",
                "version": "1.0.0"
            },
            {
                "name": "Terraria",
                "version": "1.0.0"
            },
            {
                "name": "Fallout 4",
                "version": "1.0.0"
            }
        ])JSON");

        ofstream file(filename);
        file << games_data.dump(4);
        file.close();
    } else {
        cout << filename << " already exists." << endl;
    }
}

void initialize_mods_db() {
    string filename = "data/modsDB.json";
    if (!filesystem::exists(filename)) {
        cout << "Creating " << filename << "..." << endl;
        json mods_data = json::parse(R"JSON({
            "Skyrim": [
                {
                    "dependencies": ["SKSE"],
                    "name": "SkyUI",
                    "version": "5.2"
                },
                {
                    "dependencies": ["SKSE"],
                    "name": "RaceMenu",
                    "version": "0.4.19"
                },
                {
                    "dependencies": ["SKSE"],
                    "name": "Alternate Start - Live Another Life",
                    "version": "4.1.4"
                }
            ],
            "Minecraft": [
                {
                    "dependencies": ["Minecraft Forge"],
                    "name": "Just Enough Items (JEI)",
                    "version": "15.2.0"
                },
                {
                    "dependencies": ["Fabric API"],
                    "name": "Sodium",
                    "version": "0.5.3"
                },
                {
                    "dependencies": ["Minecraft Forge"],
                    "name": "Biomes O' Plenty",
                    "version": "19.0.0"
                }
            ],
            "Stardew Valley": [
                {
                    "dependencies": ["SMAPI"],
                    "name": "Automate",
                    "version": "1.28.0"
                },
                {
                    "dependencies": ["SMAPI"],
                    "name": "Lookup Anything",
                    "version": "1.39.2"
                },
                {
                    "dependencies": ["SMAPI"],
                    "name": "UI Info Suite 2",
                    "version": "2.3.4"
                }
            ],
            "Terraria": [
                {
                    "dependencies": ["tModLoader"],
                    "name": "Calamity Mod",
                    "version": "2.0.3"
                },
                {
                    "dependencies": ["tModLoader"],
                    "name": "Thorium Mod",
                    "version": "1.7.0"
                }
            ],
            "Fallout 4": [
                {
                    "dependencies": ["F4SE"],
                    "name": "Achievements",
                    "version": "1.0.5"
                },
                {
                    "dependencies": ["F4SE"],
                    "name": "LooksMenu",
                    "version": "1.6.20"
                },
                {
                    "dependencies": ["F4SE"],
                    "name": "Place Everywhere",
                    "version": "1.18"
                }
            ]
        })JSON");

        ofstream file(filename);
        file << mods_data.dump(4);
        file.close();
    } else {
        cout << filename << " already exists." << endl;
    }
}

void initialize_user_db() {
    string filename = "data/userDB.json";
    if (!filesystem::exists(filename)) {
        cout << "Creating " << filename << "..." << endl;
        json user_data = json::parse(R"JSON({
            "games": {
                "Skyrim": {
                    "profiles": ["Default"]
                },
                "Minecraft": {
                    "profiles": ["Default"]
                },
                "Stardew Valley": {
                    "profiles": ["Default"]
                },
                "Terraria": {
                    "profiles": ["Default"]
                },
                "Fallout 4": {
                    "profiles": ["Default"]
                }
            }
        })JSON");

        ofstream file(filename);
        file << user_data.dump(4);
        file.close();
    } else {
        cout << filename << " already exists." << endl;
    }
}

int main() {
    // Ensure the data directory exists
    if (!filesystem::exists("data")) {
        filesystem::create_directory("data");
    }

    initialize_games_db();
    initialize_mods_db();
    initialize_user_db();

    cout << "Data initialization complete." << endl;
    
    return 0;
}
