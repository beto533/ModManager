// Copyright 2020 Arthur Sonzogni. All rights reserved.
// Use of this source code is governed by the MIT license that can be found in
// the LICENSE file.
#include <stdlib.h> // for EXIT_SUCCESS
#include <memory>   // for allocator, __shared_ptr_access
#include <string>   // for string, operator+, basic_string, to_string, char_traits
#include <vector>   // for vector, __alloc_traits<>::value_type

#include "ftxui/component/captured_mouse.hpp"     // for ftxui
#include "ftxui/component/component.hpp"          // for Menu, Renderer, Horizontal, Vertical
#include "ftxui/component/component_base.hpp"     // for ComponentBase
#include "ftxui/component/screen_interactive.hpp" // for Component, ScreenInteractive
#include "ftxui/dom/elements.hpp"                 // for text, Element, operator|, window, flex, vbox

#include <GameStorage.h>
#include <ProfileManager.h>
// #include <ModManager.h>

using namespace ftxui;
using namespace std;

Component Window(string title, Component component)
{
    return Renderer(component, [component, title] { //
        return window(text(title), component->Render()) | flex;
    });
}

int main()
{
    int menu_selected[] = {0, 0, 0};
    vector<vector<string>> menu_entries = {{}, {}, {}};

    // Populate Games, Profiles, Mods

    // Load Games
    string gameStoreFilename = "data/games.json";
    GameStorage GamesList(gameStoreFilename);

    for (Game g : GamesList.loadGames())
    {
        // cout << g.name << " " << g.version << endl;
        menu_entries[0].push_back(g.name);
    }

    int menu_selected_global = 0;
    auto menu_global = Container::Vertical(
        {
            Window("Games", Menu(&menu_entries[0], &menu_selected[0])),
            //   Window("Profiles", Menu(&menu_entries[1], &menu_selected[1])),
            //   Window("Mods", Menu(&menu_entries[2], &menu_selected[2])),
        },
        &menu_selected_global);

    auto info = Renderer([&]
                         {
    int g = menu_selected_global;
    string value = menu_entries[g][menu_selected[g]];
    return window(text("Content"),  //
                hbox({
                    vbox({
                          text("Current Game: " +
                              (GamesList.loadGames().at(menu_selected[0]).name)),
                          text("Profile:      Profile_One"),
  
                          //   text("menu_selected[2]     = " +
                          //        to_string(menu_selected[2])),
                    }),
                    vbox({
                          text(" Current Game: " +
                              (GamesList.loadGames().at(menu_selected[0]).name)),
                          text(" Profile:      Profile_One"),
  
                          //   text("menu_selected[2]     = " +
                          //        to_string(menu_selected[2])),
                    })
                }
            )) |
            flex; });

    auto global = Container::Horizontal({
        menu_global,
        info,
    });

    auto screen = ScreenInteractive::TerminalOutput();
    screen.Loop(global);
    return EXIT_SUCCESS;
}