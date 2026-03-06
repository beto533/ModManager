#include <GameStorage.h>
#include <iostream>

int main() {
    GameStorage storage("data/games.json");

    storage.printGames();

    try {
        //registering new random games
        storage.registerGame({"Skyrim", "1.0.0"});
        storage.registerGame({"Minecraft", "1.20.1"});
    } catch (const std::exception& e) {
        std::cout << "Note: " << e.what() << std::endl;
    }

    storage.printGames();

    try {
        storage.registerGame({"Skyrim", "1.0.0"});
    } catch (const std::exception& e) {
        std::cout << "Duplicate test: " << e.what() << std::endl;
    }

    try {
        storage.removeGame("Skyrim");
        std::cout << "Skyrim removed successfully." << std::endl;
    } catch (const std::exception& e) {
        std::cout << e.what() << std::endl;
    }

    storage.printGames();

    try {
        storage.removeGame("Skyrim");
        std::cout << "Skyrim removed successfully." << std::endl;
    } catch (const std::exception& e) {
        std::cout << e.what() << std::endl;
    }

    try {
        storage.registerGame({"Skyrim", "1.0.0"});
    } catch (const std::exception& e) {
        std::cout << "Duplicate test: " << e.what() << std::endl;
    }

    storage.printGames();

    return 0;
}