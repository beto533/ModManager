cmake_minimum_required(VERSION 3.14)
project(ModManager VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Terminal UI && JSON
add_subdirectory(external/ftxui)
add_subdirectory(external/json) 
add_subdirectory(external/googletest) 


set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/build)
set(JSON_BuildTests OFF CACHE INTERNAL "")

set(RUNTIME_DATA_DIR "${CMAKE_BINARY_DIR}/data")
file(MAKE_DIRECTORY ${RUNTIME_DATA_DIR})

# Executables

# GAMES
add_executable(game
  src/GameStorage.cpp
  src/GameTest.cpp
)
target_compile_definitions(game PRIVATE DATA_DIR="${RUNTIME_DATA_DIR}")
target_link_libraries(game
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
if (CMAKE_CXX_COMPILER_ID STREQUAL "GNU" AND
    CMAKE_CXX_COMPILER_VERSION VERSION_LESS 9.0)
    target_link_libraries(profile PRIVATE stdc++fs)
endif()


target_include_directories(profile
  PRIVATE include
)

target_include_directories(mod
  PRIVATE include
)

target_include_directories(game
  PRIVATE include
)

add_executable(profile_test
  src/ProfileTest.cpp
)

TARGET_LINK_LIBRARIES(profile_test 
  PRIVATE gmock gtest gtest_main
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
if (CMAKE_CXX_COMPILER_ID STREQUAL "GNU" AND
    CMAKE_CXX_COMPILER_VERSION VERSION_LESS 9.0)
    target_link_libraries(menu PRIVATE stdc++fs)
endif()