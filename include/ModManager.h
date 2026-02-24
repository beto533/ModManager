#ifndef MODMANAGER_H
#define MODMANAGER_H

#include <vector>
#include <string>
#include "Mod.h"

class ModManager {
	public:
		explicit ModManager(const string& filename);

		vector<Mod> loadMods() const;
		void saveMods(const vector<Mod>& mods) const;
		void registerMod(const Mod& mod) const;

	private:
		string filename_;
};

#endif
