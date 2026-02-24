#ifndef MODSTORAGE_H
#define MODSTORAGE_H

#include <vector>
#include <string>
#include "Mod.h"

class ModStorage {
	public:
		explicit ModStorage(const string& filename);

		vector<Mod> loadMods() const;
		void saveMods(const vector<Mod>& mods) const;
		void registerMod(const Mod& mod) const;

	private:
		string filename_;
};

#endif
