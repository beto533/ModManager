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

#include <AppManager.h>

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
    // fields are empty because they don't do anything
    AppManager App("data/games.json", "");

    /*
        Menu Selected
            0. Current Game
            1. Current Profile
    */
    int menu_selected[] = {0, 0};
    vector<vector<string>> menu_entries = {{}, {}, {}};

    // Populate Games, Profiles, Mods

    // Load Games
    // string gameStoreFilename = "data/games.json";
    // GameStorage GamesList(gameStoreFilename);

    vector<vector<string>> MOCK_PROFILE = {
        {
            "profile_one",
            "profile_two",
            "profile_three",
            "profile_four"
        }, 
        {
            "profile_five",
            "profile_six",
            "profile_seven",
            "profile_eight"
        }
    };

    for (Game g : App.listGames())
    {
        // cout << g.name << " " << g.version << endl;
        menu_entries[0].push_back(g.name);
    }

    int selected_game = 0;

    // Populate Profile Menus
    vector<Component> profile_menus;
    for (int i = 0; i < MOCK_PROFILE.size(); i++) {
        profile_menus.push_back(Menu(&MOCK_PROFILE[i], &menu_selected[1]));
    }
    auto profile_menu_container = Container::Tab(profile_menus, &menu_selected[0]);

    auto selection_menu = Container::Vertical({  
        Window("Games", Menu(&menu_entries[0], &menu_selected[0])),
        Window("Profiles", profile_menu_container)
    });

    auto info = Renderer([&] {
        int g = selected_game;
        string value = menu_entries[g][menu_selected[g]];
        
        return window(
            text("Current Profile"), 
            hbox({
                vbox({
                    text("Current Game: " + ( App.listGames().at(menu_selected[0]).name )),
                    text("Profile:      " + ( MOCK_PROFILE[menu_selected[0]][menu_selected[1]] ) ),
                }),
            })
        ) | flex; }
    );

    bool bool1 = false;
    bool bool2 = false;
    bool bool3 = false;
    bool bool4 = false;

    auto modslist = Container::Vertical({
        // text("Hello"),
        Checkbox("- Mod 1", &bool1), 
        Checkbox("- Mod 2", &bool2), 
        Checkbox("- Mod 3", &bool3), 
        Checkbox("- Mod 4", &bool4), 
    });


    auto global = Container::Horizontal({
        selection_menu,
        info,
        Window("Mods List", modslist) 
    });

    auto screen = ScreenInteractive::TerminalOutput();
    screen.Loop(global);
    return EXIT_SUCCESS;
}