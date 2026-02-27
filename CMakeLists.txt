cmake_minimum_required(VERSION 3.14)
project(ModManager VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# Optional: specify C++ standard
set(JSON_BuildTests OFF CACHE INTERNAL "")

# Terminal UI Cmake
add_subdirectory(external/ftxui)
add_subdirectory(external/json) 


set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/build)
set(JSON_BuildTests OFF CACHE INTERNAL "")


# Executables

# GAMES
add_executable(register_game
  src/register_game.cpp
  src/GameStorage.cpp
)
target_link_libraries(register_game
  PRIVATE nlohmann_json::nlohmann_json
)
# MODS
add_executable(mod
  src/ModManager.cpp
)
target_link_libraries(mod
  PRIVATE nlohmann_json::nlohmann_json
)
  
# PROFILE 
add_executable(profile 
  src/ProfileTest.cpp
  src/ProfileManager.cpp
)
target_link_libraries(profile
  PRIVATE nlohmann_json::nlohmann_json
)

target_include_directories(profile
  PRIVATE include
)
if (CMAKE_CXX_COMPILER_ID STREQUAL "GNU" AND
    CMAKE_CXX_COMPILER_VERSION VERSION_LESS 9.0)
    target_link_libraries(profile stdc++fs)
endif()

target_include_directories(mod
  PRIVATE include
)

target_include_directories(register_game
  PRIVATE include
)


target_link_libraries(mod
  PRIVATE ftxui::screen
  PRIVATE ftxui::dom
  PRIVATE ftxui::component
  PRIVATE nlohmann_json::nlohmann_json
)

# Menu
add_executable(menu 
  src/Menu.cpp
  # src/ModManager.cpp

  src/ProfileManager.cpp
  src/GameStorage.cpp
)
target_link_libraries(menu
  PRIVATE ftxui::screen
  PRIVATE ftxui::dom
  PRIVATE ftxui::component
  PRIVATE nlohmann_json::nlohmann_json
)
target_include_directories(menu
  PRIVATE include
)