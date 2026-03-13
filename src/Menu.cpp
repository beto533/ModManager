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
    // This will hold the Container::Tab for this game's profiles' mods
    Component mods_for_profiles_container;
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

        // POPULATE PROFILE DATA
        for (Profile* p : profileManager.listProfilesByGameName(g.name)) {
            ProfileState tempProfileState;
            tempProfileState.name = p->getName();
            tempProfileState.profile = p;

            vector<Mod> activeMods = p->getMods();
            for (int mod_idx = 0; mod_idx < newGameState.modsList.size(); mod_idx++) {
                const Mod& gameMod = newGameState.modsList[mod_idx];
                ModState newModState;
                newModState.mod_index = mod_idx;

                bool isActive = false;
                for (const Mod& activeMod : activeMods) {
                    if (gameMod.name == activeMod.name) {
                        isActive = true;
                        break;
                    }
                }
                newModState.active = isActive;
                tempProfileState.modStates.push_back(newModState);
            }

            // Push the state to get a persistent location
            newGameState.profileStateList.push_back(tempProfileState);
            newGameState.profileNameList.push_back(p->getName());
        }
        global_game_state.push_back(newGameState);
    }

    for (int game_idx = 0; game_idx < global_game_state.size(); ++game_idx) {
        GameState& game_state = global_game_state[game_idx];

        // Now create buttons using references to the persistent ProfileState objects
        for(int profile_idx = 0; profile_idx < game_state.profileStateList.size(); ++profile_idx) {
            ProfileState& profile_state = game_state.profileStateList[profile_idx];

            for (int mod_state_idx = 0; mod_state_idx < profile_state.modStates.size(); ++mod_state_idx) {
                ModState& mod_state = profile_state.modStates[mod_state_idx];
                const Mod& mod = game_state.modsList[mod_state.mod_index];

                profile_state.modButtons.push_back(Checkbox({
                    .label = &mod.name,
                    .checked = &mod_state.active,
                    .on_change = [game_idx, profile_idx, mod_state_idx] {
                        GameState& game = global_game_state[game_idx];
                        ProfileState& profile = game.profileStateList[profile_idx];
                        ModState& mod_state_ref = profile.modStates[mod_state_idx];
                        const Mod& mod_ref = game.modsList[mod_state_ref.mod_index];

                        if (mod_state_ref.active) {
                            profile.profile->addMod(mod_ref);
                        } else {
                            profile.profile->removeMod(mod_ref);
                        }
                    },
                }));
            }
        }

        vector<Component> mods_per_profile_container;
        for (ProfileState& profile_state : game_state.profileStateList) {
            mods_per_profile_container.push_back(Container::Vertical(profile_state.modButtons));
        }
        game_state.mods_for_profiles_container = Container::Tab(mods_per_profile_container, &game_state.currentProfileIndex);
    }
}

int main()
{
    auto screen = ScreenInteractive::TerminalOutput();

    init_games();

    int CURRENT_GAME_INDEX = 0;

    auto menu_of_games = Radiobox({
        .entries = &global_game_names,
        .selected = &CURRENT_GAME_INDEX,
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
        mods_per_game_container.push_back(game_state.mods_for_profiles_container);
    }
    auto mod_container = Container::Tab(mods_per_game_container, &CURRENT_GAME_INDEX);

    string newProfileName;
    auto global = Container::Horizontal({
        Container::Vertical({
            Window("Games", menu_of_games),
            Window("Add Profile",
                Container::Vertical({
                    Input(&newProfileName, "new profile..."),
                    Button("+", [&] {
                        if (newProfileName.empty()) return;

                        int game_idx = CURRENT_GAME_INDEX;
                        vector<Game> games = gameStorage.getGames();
                        Game currentGame = games.at(game_idx);

                        Profile* newProfile = profileManager.createProfile(newProfileName, currentGame);

                        GameState& gameState = global_game_state[game_idx];

                        // Temporary Profile State
                        ProfileState tempProfileState;
                        tempProfileState.name = newProfile->getName();
                        tempProfileState.profile = newProfile;
                        for (int i = 0; i < gameState.modsList.size(); i++) {
                            const Mod& gameMod = gameState.modsList[i];
                            ModState newModState;

                            newModState.mod_index = i;
                            newModState.active = false;
                            tempProfileState.modStates.push_back(newModState);
                        }

                        gameState.profileNameList.push_back(newProfile->getName());
                        gameState.profileStateList.push_back(tempProfileState);
                        
                        int profile_idx = gameState.profileStateList.size() - 1;
                        ProfileState& newProfileState = gameState.profileStateList[profile_idx];

                        // Create Buttons
                        for (int mod_state_idx = 0; mod_state_idx < newProfileState.modStates.size(); ++mod_state_idx) {
                            ModState& mod_state = newProfileState.modStates[mod_state_idx];
                            const Mod& mod = gameState.modsList[mod_state.mod_index];
                            
                            newProfileState.modButtons.push_back(Checkbox({
                                .label = &mod.name,
                                .checked = &mod_state.active,
                                .on_change = [game_idx, profile_idx, mod_state_idx] {
                                    GameState& game = global_game_state[game_idx];
                                    ProfileState& profile = game.profileStateList[profile_idx];
                                    ModState& mod_state_ref = profile.modStates[mod_state_idx];
                                    const Mod& mod_ref = game.modsList[mod_state_ref.mod_index];

                                    if (mod_state_ref.active) {
                                        profile.profile->addMod(mod_ref);
                                    } else {
                                        profile.profile->removeMod(mod_ref);
                                    }
                                },
                            }));
                        }

                        // Add the new UI component
                        auto new_mods_for_profile = Container::Vertical(newProfileState.modButtons);
                        gameState.mods_for_profiles_container->Add(new_mods_for_profile);

                        // Reset the Placeholder
                        newProfileName = "";
                    })
                })
            )
        }),
        Window("Profiles", profile_container),
        Window("Mods", mod_container)
    });

    screen.Loop(global);
    return EXIT_SUCCESS;
}