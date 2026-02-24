#include "DependencyChecker.h"
#include <fstream>
#include <stdexcept>

using std::ifstream;

DependencyChecker::DependencyChecker(const string& filename) : filename_(filename) {}

vector<Mod> DependencyChecker::loadInstalledMods() const {
    ifstream file(filename_);
    if (!file.is_open()) {
        return {};
    }

    json j;
    file >> j;

    return j.get<vector<Mod>>();
}

