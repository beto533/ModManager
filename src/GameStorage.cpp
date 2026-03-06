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

vector<Game> GameStorage::getGames() const {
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


