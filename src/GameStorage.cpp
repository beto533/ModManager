#include "GameStorage.h"
#include <fstream>
#include <stdexcept>
#include <iostream>

using std::ifstream;
using std::ofstream;

GameStorage::GameStorage(const string& filename) : filename_(filename) {
    load(); //load games json file at startup
}

void GameStorage::load() {
    ifstream file(filename_);
    if (!file.is_open()) {
        games_.clear();
        return;
    }

    try {
        json j;
        file >> j;
        games_ = j.get<vector<Game>>();
    } catch (const json::exception& e) {
        std::cerr << "Error parsing JSON in " << filename_ << ": " << e.what() << std::endl;
        games_.clear(); 
    }
}

void GameStorage::save() const {
    ofstream file(filename_);
    if (!file.is_open()) {
        throw std::runtime_error("Failed to open games file for writing");
    }

    json j = games_;
    file << j.dump(4);
}

void GameStorage::registerGame(const Game& game) {
    for (const auto& g : games_) {
        if (g.name == game.name) {
            throw std::runtime_error("Game already registered");
        }
    }

    games_.push_back(game);
    save(); //autosave change to JSON
}

void GameStorage::removeGame(const string& gameName) {
    bool found = false;

    for (int i = 0; i < games_.size(); ++i) {
        if (games_[i].name == gameName) {
            games_.erase(games_.begin() + i);
            found = true;
            break;
        }
    }

    if (!found) {
        throw std::runtime_error("Game not found: " + gameName);
    }
    save(); //autosave change to JSON
}

const vector<Game>& GameStorage::getGames() const {
    return games_;
}

void GameStorage::printGames() const {
    if (games_.empty()) {
        std::cout << "No games registered." << std::endl;
        return;
    }

    std::cout << "Registered games:" << std::endl;
    for (const auto& game : games_) {
        std::cout << "- " << game.name << " (v" << game.version << ")" << std::endl;
    }
}

const Game& GameStorage::getGame(const string& name) const {
    for (const auto& game: games_) {
        if (game.name == name) {
            return game;
        }
    }
    throw std::runtime_error("Game not found: " + name);
}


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

    try {
        const Game& game = storage.getGame("Skyrim");
        std::cout << "Found game: " << game.name << " version " << game.version << std::endl;
    } catch (const std::exception& e) {
        std::cout << e.what() << std::endl;
    }

    try {
        const Game& game = storage.getGame("Fail");
        std::cout << game.name << std::endl;
    } catch (const std::exception& e) {
        std::cout << e.what() << std::endl;
    }

    return 0;
}