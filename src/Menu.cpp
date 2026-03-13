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


GameStorage gameStorage("data/gamesDB.json");
    ModManager modManager("data/modsDB.json");
    ProfileManager profileManager("data/userDB.json");


struct ModState {
    int mod_index;
    bool active;
};

struct ProfileState {
    string name;
    Profile* profile;
    vector<ModState> modStates;
    vector<Component> modButtons;
};

struct GameState {
    vector <Mod> modsList;
    vector <ProfileState> profileStateList;
    vector <string> profileNameList;

    int currentProfileIndex = 0;

};

vector<GameState> global_game_state = {};
vector<string> global_game_names = {};

void init_games() {
    vector<Game> gameStorageGames = gameStorage.getGames();
    for (int i = 0; i < gameStorageGames.size(); i++) {
        // SET GAME
        Game g = gameStorageGames.at(i);
        modManager.changeGame(g.name);

        global_game_names.push_back(g.name);

        // SET GAME STATE
        GameState newGameState;
        newGameState.modsList = modManager.listMods();

        cout << "MODS: " << newGameState.modsList.size() << endl;

        // POPULATE PROFILE DATA
        for (Profile* p : profileManager.listProfilesByGameName(g.name)) {
            cout << "FOUND PROFILE: " << p->getName() << endl;
            // SET PROFILE STATE
            ProfileState newProfileState; 
            newProfileState.name = p->getName();
            newProfileState.profile = p;

            // ADD MODS TO LIST OF MODS IN PROFILE FROM GAME
            vector<Mod> activeMods = p->getMods();

            for (int mod_idx = 0; mod_idx < newGameState.modsList.size(); mod_idx++) {
                const auto& gameMod = newGameState.modsList[mod_idx];
                ModState newModState;
                newModState.mod_index = mod_idx;

                bool isActive = false;
                for (const auto& activeMod : activeMods) {
                    if (gameMod.name == activeMod.name) {
                        isActive = true;
                        break;
                    }
                }
                newModState.active = isActive;

                newProfileState.modStates.push_back(newModState);
            }

            // ADD PROFILE TO LIST OF PROFILES
            newGameState.profileNameList.push_back(p->getName());
            newGameState.profileStateList.push_back(newProfileState);
        }
        cout << newGameState.profileNameList.size() << endl;
        global_game_state.push_back(newGameState);



    }
}

int main()
{
    auto screen = ScreenInteractive::TerminalOutput();

    init_games();

    for (GameState& game_state : global_game_state) {
        for (ProfileState& profile_state : game_state.profileStateList) {
            for (ModState& mod_state : profile_state.modStates) {
                const Mod& mod = game_state.modsList[mod_state.mod_index];
                profile_state.modButtons.push_back(Checkbox({
                    .label = &mod.name,
                    .checked = &mod_state.active,
                    .on_change = [&] {
                        if (mod_state.active) {
                            profile_state.profile->addMod(mod);
                        } else {
                            profile_state.profile->removeMod(mod);
                        }
                    },
                }));
            }
        }
    }

    int CURRENT_GAME_INDEX = 0;

    auto menu_of_games = Radiobox({
        .entries = &global_game_names,
        .selected = &CURRENT_GAME_INDEX,
        // .on_change = [&] {
        // }
    });

    vector<Component> profile_menus;
    for (int i = 0; i < global_game_state.size(); i++) {
        profile_menus.push_back(Radiobox({
            .entries = &global_game_state[i].profileNameList,
            .selected = &global_game_state[i].currentProfileIndex,
        }));
    }

    auto profile_container = Container::Tab(profile_menus, &CURRENT_GAME_INDEX);

    vector<Component> mods_per_game_container;
    for (GameState& game_state : global_game_state) {
        vector<Component> mods_per_profile_container;
        for (ProfileState& profile_state : game_state.profileStateList) {
            mods_per_profile_container.push_back(Container::Vertical(profile_state.modButtons));
        }
        mods_per_game_container.push_back(Container::Tab(mods_per_profile_container, &game_state.currentProfileIndex));
    }
    auto mod_container = Container::Tab(mods_per_game_container, &CURRENT_GAME_INDEX);

    auto global = Container::Horizontal({
        Window("Games", menu_of_games),
        Window("Profiles", profile_container),
        Window("Mods", mod_container)
    });

    screen.Loop(global);
    return EXIT_SUCCESS;
}