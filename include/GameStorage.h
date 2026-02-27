#ifndef GAMESTORAGE_H
#define GAMESTORAGE_H

#include <vector>
#include <string>
#include "Game.h"

class GameStorage {
	public:
		explicit GameStorage(const string& filename);

		vector<Game> loadGames() const; //load all saved games
		void saveGames(const vector<Game>& games) const; //save all games
		void registerGame(const Game& game) const; //add a game

		// void removeGame(const string& GameName) const; // remove a game
		// vector<Game> findGameByName(const string& name) const; //find game
		// bool gameExists(const string& name) const;



	private:
		string filename_;
};

#endif
