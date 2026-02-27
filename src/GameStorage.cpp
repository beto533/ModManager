#include "GameStorage.h"
#include <fstream>
#include <stdexcept>
#include <iostream>

using std::ifstream;
using std::ofstream;

GameStorage::GameStorage(const string& filename) : filename_(filename) {}

vector<Game> GameStorage::loadGames() const {
    ifstream file(filename_);
    if (!file.is_open()) {
        return {};
    }
    try {
        json j;
        file >> j;
        return j.get<vector<Game>>();
    } catch (const json::exception& e) {
        std::cerr << "Error parsing JSON in " << filename_ << ": " << e.what() << std::endl;
        return {}; 
    }
}

void GameStorage::saveGames(const vector<Game>& games) const {
    ofstream file(filename_);

    if (!file.is_open()) {
        throw std::runtime_error("Failed to open games file for writing");
    }

    json j = games;
    file << j.dump(4);
}

void GameStorage::registerGame(const Game& game) const {
    auto games = loadGames();

    for (const auto& g : games) {
        if (g.name == game.name) {
            throw std::runtime_error("Game already registered");
        }
    }

    games.push_back(game);
    saveGames(games);
}
