#ifndef GAMESTORAGE_H
#define GAMESTORAGE_H

#include <vector>
#include <string>
#include "Game.h"

class GameStorage {
	public:
		explicit GameStorage(const string& filename);

		vector<Game> loadGames() const;
		void saveGames(const vector<Game>& games) const;
		void registerGames(const Game& game) const;

	private:
		string filename_;
};

#endif
