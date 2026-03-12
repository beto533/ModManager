#include <iostream>
#include <vector>
#include <string>

#include "AppManager.h"

using namespace std;

void init_data() {

}

int main() {
    AppManager app("data/gamesDB.json", "data/modsDB.json");
    app.setActiveGame("Minecraft");
    init_data();

}