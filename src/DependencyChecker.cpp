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

vector<string> DependencyChecker::findMissingDependencies(const Mod& mod) const {
    auto installed = loadInstalledMods();
    vector<string> missing;

    for (const auto& dependency : mod.dependencies) {
        bool found = false;

        for (const Mod& m : installed) {
            if (m.name == dependency && m.game == mod.game) {
                found = true;
                break;
            }
        }
        
        if (!found) {
        missing.push_back(dependency);
        }
    }

    return missing;
}
