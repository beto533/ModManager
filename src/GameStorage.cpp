#include "GameStorage.h"
#include <fstream>
#include <stdexcept>
#include <iostream>
#include <cctype>

using namespace std;

string toLower(const string& gamename) {
    string result = gamename;
    for (char& c : result) {
        c = static_cast<char>(tolower(static_cast<unsigned char>(c)));
    }
    return result;
}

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
        cerr << "Error parsing JSON in " << filename_ << ": " << e.what() << endl;
        games_.clear(); 
    }
}

void GameStorage::save() const {
    ofstream file(filename_);
    if (!file.is_open()) {
        throw runtime_error("Failed to open games file for writing");
    }

    json j = games_;
    file << j.dump(4);
}

void GameStorage::registerGame(const Game& game) {
    if (gameExists(game.name)) {
        throw runtime_error("Game already registered");
    }

    games_.push_back(game);
    save(); //autosave change to JSON
}

void GameStorage::removeGame(const string& gameName) {
    bool found = false;

    for (int i = 0; i < games_.size(); ++i) {
        if (toLower(games_[i].name) == toLower(gameName)) {
            games_.erase(games_.begin() + i);
            found = true;
            break;
        }
    }

    if (!found) {
        throw runtime_error("Game not found: " + gameName);
    }
    save(); //autosave change to JSON
}

const vector<Game>& GameStorage::getGames() const {
    return games_;
}

const Game& GameStorage::getGame(const string& name) const {
    for (const auto& game: games_) {
        if (toLower(game.name) == toLower(name)) {
            return game;
        }
    }
    throw std::runtime_error("Game not found: " + name);
}

bool GameStorage::gameExists(const string& name) const {
    for (const auto& game : games_) {
        if (toLower(game.name) == toLower(name)) {
            return true;
        }
    }
    return false;
}