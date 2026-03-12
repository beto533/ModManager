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
#include <ftxui/component/loop.hpp>

#include <AppManager.h>
#include <GameStorage.h>
#include <ProfileManager.h>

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
    // AppManager App("data/games.json", "");
    GameStorage gameStorage("data/gamesDB.json");
    ProfileManager profileManager;
    /*
        Menu Selected
            0. Current Game
            1. Current Profile
    */
    int game_selected_index = 0;
    int profile_selected_index = 0;
    vector<string> games_menu_list;
    vector<string> profiles_menu_list;

    // Populate Games, Profiles, Mods

    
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
    
    for (Game g : gameStorage.getGames())
    {
        // cout << g.name << " " << g.version << endl;
        games_menu_list.push_back(g.name);
        profileManager.createProfile("DogWater", g);
    }
    
    int selected_game = 0;
    for (Profile* p : profileManager.listProfiles()) {
        cout << p->getName() << endl;
    }
    // Populate Profile Menus
    vector<Component> profile_menus;
    for (int i = 0; i < MOCK_PROFILE.size(); i++) {
        profile_menus.push_back(Radiobox({
            .entries = &MOCK_PROFILE[i],
            .selected = &profile_selected_index,
        }));
    }
    auto profile_menu_container = Container::Tab(profile_menus, &game_selected_index);

    // displayed_profiles = &MOCK_PROFILE[0];
    // auto profile_menu_container = Radiobox({
    //     .entries = displayed_profiles,
    //     .selected = &profile_selected_index
    // });
    int last_game_index = -1;
    // auto profile_menu_container = Renderer([&] {

    //     // if (game_selected_index != last_game_index) {
    //     //     last_game_index = game_selected_index;
    //     // }
    //     return Radiobox({
    //         &MOCK_PROFILE[game_selected_index], 
    //         &profile_selected_index
    //     })->Render();
    // });

    auto info = Renderer([&] {
        return window(
            text("Current Profile"), 
            hbox({
                vbox({
                    text("   Game: " + ( gameStorage.getGames().at(game_selected_index).name )),
                    text("Profile: " + ( MOCK_PROFILE[game_selected_index][profile_selected_index] ) ),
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
    auto screen = ScreenInteractive::TerminalOutput();

    string newProfileName = "";
    auto global = Container::Horizontal({
        Container::Vertical({
            Window(
                "Games", 

                Radiobox({
                    .entries = &games_menu_list,
                    .selected = &game_selected_index,
                    .on_change = [&] {
                        profile_selected_index = 0;
                        screen.PostEvent(Event::Custom);
                    }
                })

            ),
            info,

            Window(
                "Create Profile", 
                Container::Vertical({
                    Input(&newProfileName, "new profile..."),
                    Button("+", [&] {
                        if (!newProfileName.empty()) {
                            MOCK_PROFILE[game_selected_index].push_back(newProfileName);
                            newProfileName = "";
                        }
                    })
                })
            ),
        }),

        profile_menu_container | border | flex,
        Window("Mods List", modslist), 
    });

    screen.Loop(global);
    // Loop loop(&screen, global);
    // while(!loop.HasQuitted()) {
    //     // Request a new frame to be drawn.
    //     screen.RequestAnimationFrame();

    //     // Execute events, and draw the next frame.
    //     loop.RunOnce();
    // }
    return EXIT_SUCCESS;
}