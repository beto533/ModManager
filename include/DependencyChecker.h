#ifndef DEPENDENCYCHECKER_H
#define DEPENDENCYCHECKER_H

#include "mod.h"

class DependencyChecker {
    public:
        DependencyChecker(const string& filename);

        vector<Mod> loadInstalledMods() const;
        vector<string> findMissingDependencies(const Mod& mod) const;

    private:
        string filename_;
};

#endif