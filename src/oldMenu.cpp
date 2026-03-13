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

struct ProfileState {
    vector<bool> modBoolList = {};
};
struct GameState {
    vector<ProfileState>* profiles = {};
};


int main()
{
    // fields are empty because they don't do anything
    // AppManager App("data/games.json", "");
    GameStorage gameStorage("data/gamesDB.json");
    ModManager modManager("data/modsDB.json");
    ProfileManager profileManager;
    /*
        Menu Selected
            0. Current Game
            1. Current Profile
    */
    int game_selected_index = 0;
    int profile_selected_index = 0;
    vector<string> games_menu_list;

    // Populate Games, Profiles, Mods

    
    vector<vector<string>> PROFILE_NAMES = {};
    vector<vector<string>> MASTER_MOD_NAMES = {};

    vector<Component> mods_menu;

    vector<vector<ProfileState>> GAME_DATA_STATES = {};
    
    for (int i = 0; i < gameStorage.getGames().size(); i++)
    {
        // INIT GAMES
        Game g = gameStorage.getGames().at(i);
        games_menu_list.push_back(g.name);

        // INIT MASTER MOD LIST
        modManager.changeGame(g.name);
        vector<Mod> gameModList = modManager.listMods();

        // INIT PROFILES
        vector<string> newProfileList = {} ;
        profileManager.createProfile("default", g);
        PROFILE_NAMES.push_back(newProfileList);

        ProfileState newProfileState;
        for (Profile* p : profileManager.listProfilesByGameName(g.name)) {
            newProfileState.modBoolList = {};

            
            PROFILE_NAMES[i].push_back(p->getName());
            
            for (Mod m : gameModList) {
                newProfileState.modBoolList.push_back(false);
            }
        }

        // INIT MODS
    

        // mods_menu.push_back(Container::Vertical(emptyCheckboxVector));

        // GAME_DATA_STATES.push_back(newProfileState);

    }
    
    // POPULATE PROFILE MENU COMPONENT LIST
    vector<Component> profile_menus;
    for (int i = 0; i < PROFILE_NAMES.size(); i++) {
        profile_menus.push_back(Radiobox({
            .entries = &PROFILE_NAMES[i],
            .selected = &profile_selected_index,
            .on_change = [&] {
                
            }
        }));
    }

    // DEFINE CONTAINERS FOR PROFILES AND MENU
    auto profile_menu_container = Container::Tab(profile_menus, &game_selected_index);
    auto mods_menu_container = Container::Tab(mods_menu, &game_selected_index);

    auto info = Renderer([&] {
        return window(
            text("Current Profile"), 
            hbox({
                vbox({
                    text("   Game: " + ( gameStorage.getGames().at(game_selected_index).name )),
                    text("Profile: " + ( PROFILE_NAMES[game_selected_index][profile_selected_index] ) ),
                }),
            })
        ) | flex; }
    );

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
                            Profile* newProfile = profileManager.createProfile(newProfileName,gameStorage.getGames().at(game_selected_index));

                            PROFILE_NAMES[game_selected_index].push_back(newProfile->getName());

                            newProfileName = "";
                        }
                    })
                })
            ),
        }),

        profile_menu_container | border | flex,
        mods_menu_container | border | flex,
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