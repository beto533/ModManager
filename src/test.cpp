// #include <ftxui/dom/elements.hpp>
// #include <ftxui/screen/screen.hpp>
// #include <iostream>
 
// int main() {
//   using namespace ftxui;
 
//   Element document = hbox({
//     text("left")   | border,
//     text("middle") | border | flex,
//     text("right")  | border,
//   });
 
//   auto screen = Screen::Create(Dimension::Full(), Dimension::Fit(document));
//   Render(screen, document);
//   screen.Print();
// }

#include "GameStorage.h"
#include <iostream>

int main() {
    GameStorage storage("games.json");

    try {
        //registering new random games
        storage.registerGames({"Skyrim", "1.0.0"});
        storage.registerGames({"Minecraft", "1.20.1"});
    } catch (const std::exception& e) {
        std::cout << "Note: " << e.what() << std::endl;
    }

    //load games
    auto games = storage.loadGames();

    //print games
    std::cout << "Registered games:" << std::endl;
    for (const auto& game : games) {
        std::cout << "- " << game.name << " (v" << game.version << ")" << std::endl;
    }

    return 0;
}