#include "GameStorage.h"
#include <iostream>

int main() {
    GameStorage storage("data/games.json");

    try {
        //registering new random games
        storage.registerGame({"Skyrim", "1.0.0"});
        storage.registerGame({"Minecraft", "1.20.1"});
    } catch (const std::exception& e) {
        std::cout << "Note: " << e.what() << std::endl;
    }

    //load games
    auto games = storage.loadGames();

    //print games
    std::cout << "Registered games:" << std::endl;
    for (const auto& game : games) {
        std::cout << "- " << game.name << " (v" << game.version << ")" << std::endl;
    }

    try {
        storage.registerGame({"Skyrim", "1.0.0"});
    } catch (const std::exception& e) {
        std::cout << "Duplicate test: " << e.what() << std::endl;
    }

    return 0;
}