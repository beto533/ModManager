#ifndef GAMESTORAGE_H
#define GAMESTORAGE_H

#include <vector>
#include <string>
#include "Game.h"

using namespace std;

class GameStorage {
	public:
		explicit GameStorage(const string& filename);

		void load(); //load JSON file to our vector that contains games
		void save() const; //save our games vector to the JSON file

		void registerGame(const Game& game); //add a game to games vector
		void removeGame(const string& gameName); // remove a game

		const vector<Game>& getGames() const; //return vector with games
		void printGames() const; //print game list with game version

		const Game& getGame(const string& name) const; //find a game
		bool gameExists(const string& name) const; //checks if a game exists

	private:
		string filename_;
		vector<Game> games_;
};

#endif
