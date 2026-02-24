#include "GameManager.h"
#include <fstream>
#include <stdexcept>

using std::ifstream;
using std::ofstream;

GameManager::GameManager(const string& filename) : filename_(filename) {}

vector<Game> GameManager::loadGames() const {
    ifstream file(filename_);

    if (!file.is_open()) {
        return {};
    }

    json j;
    file >> j;

    return j.get<vector<Game>>();
}

void GameManager::saveGame(const vector<Game>& games) const {
    ofstream file(filename_);

    if (!file.is_open()) {
        throw std::runtime_error("Failed to open games file for writing");
    }

    json j = games;
    file << j.dump(4);
}

void GameManager::registerGame(const Game& game) const {
    auto games = loadGames();

    for (const auto& g : games) {
        if (g.name == game.name) {
            throw std::runtime_error("Game already registered");
        }
    }

    games.push_back(game);
    saveGame(games);
}
