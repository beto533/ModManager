#ifndef GAMEMANAGER_H
#define GAMEMANAGER_H

#include <vector>
#include <string>
#include "Game.h"

class GameManager {
	public:
		explicit GameManager(const string& filename);

		vector<Game> loadGames() const;
		void saveGame(const vector<Game>& games) const;
		void registerGame(const Game& game) const;

	private:
		string filename_;
};

#endif
