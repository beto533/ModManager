cmake_minimum_required(VERSION 3.14)
project(ModManager VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/build)
set(JSON_BuildTests OFF CACHE INTERNAL "")

# Terminal UI & JSON
add_subdirectory(external/ftxui)
add_subdirectory(external/json)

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
  src/ModStorage.cpp
)
  
# PROFILE 
add_executable(profile src/profile.cpp)
target_link_libraries(profile
  PRIVATE nlohmann_json::nlohmann_json
  PRIVATE stdc++fs
)

target_include_directories(profile
  PRIVATE include
)

target_include_directories(mod
  PRIVATE include
)

target_include_directories(register_game
  PRIVATE include
)


#target_link_libraries(profile
#  PRIVATE nlohmann_json::nlohmann_json
target_link_libraries(mod
  PRIVATE ftxui::screen
  PRIVATE ftxui::dom
  PRIVATE ftxui::component
  PRIVATE nlohmann_json::nlohmann_json
)
