#include "ModStorage.h"
#include <iostream>

int main() {
    ModStorage storage("../data/mods.json");

    try {
        //registering new random mods
        storage.registerMod({"game1","Game 1", "1.0.0", "Developer 1"});
        storage.registerMod({"game2","Game 2", "1.1.0", "Developer 2"});
    } catch (const std::exception& e) {
        std::cout << "Note: " << e.what() << std::endl;
    }

    //load mods
    auto mods = storage.loadMods();

    //print mods
    std::cout << "Registered mods:" << std::endl;
    for (const auto& mod : mods) {
        std::cout << "- " << mod.name << " (v" << mod.version << ")" << std::endl;
    }

    return 0;
}