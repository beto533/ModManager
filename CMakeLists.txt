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
set(RUNTIME_PROFILES_DIR "${CMAKE_BINARY_DIR}/data/profiles")
file(MAKE_DIRECTORY ${RUNTIME_DATA_DIR})
file(MAKE_DIRECTORY ${RUNTIME_PROFILES_DIR})

enable_testing()
# ------------------------------------------------------------------
# APP
# ------------------------------------------------------------------
# add_executable(app.out
#   src/AppTest.cpp
#   src/AppManager.cpp
#   src/GameStorage.cpp
#   src/ModManager.cpp
#   src/ProfileManager.cpp
# )

# target_include_directories(app.out
#   PRIVATE include
# )

# target_compile_definitions(app.out
#   PRIVATE DATA_DIR="${RUNTIME_DATA_DIR}"
# )

# target_link_libraries(app.out
#   PRIVATE ftxui::screen
#   PRIVATE ftxui::dom
#   PRIVATE ftxui::component
#   PRIVATE nlohmann_json::nlohmann_json
#   PRIVATE gmock gtest gtest_main
# )

# if (CMAKE_CXX_COMPILER_ID STREQUAL "GNU" AND
#     CMAKE_CXX_COMPILER_VERSION VERSION_LESS 9.0)
#     target_link_libraries(app.out PRIVATE stdc++fs)
# endif()

# ------------------------------------------------------------------
# PROFILE TESTS
# ------------------------------------------------------------------
add_executable(profile_test.out
  src/ProfileTest.cpp
  src/ProfileManager.cpp
)

target_include_directories(profile_test.out
  PRIVATE include
)

target_link_libraries(profile_test.out
  PRIVATE GTest::gtest
  PRIVATE GTest::gtest_main
  PRIVATE GTest::gmock
  PRIVATE nlohmann_json::nlohmann_json
)

if (CMAKE_CXX_COMPILER_ID STREQUAL "GNU" AND
    CMAKE_CXX_COMPILER_VERSION VERSION_LESS 9.0)
    target_link_libraries(profile_test.out PRIVATE stdc++fs)
endif()

# Menu
add_executable(menu.out
  src/Menu.cpp
  src/ModManager.cpp
  src/ProfileManager.cpp
  src/GameStorage.cpp
)
target_link_libraries(menu.out
  PRIVATE ftxui::screen
  PRIVATE ftxui::dom
  PRIVATE ftxui::component
  PRIVATE nlohmann_json::nlohmann_json
)
target_include_directories(menu.out
  PRIVATE include
)
if (CMAKE_CXX_COMPILER_ID STREQUAL "GNU" AND
    CMAKE_CXX_COMPILER_VERSION VERSION_LESS 9.0)
    target_link_libraries(menu.out PRIVATE stdc++fs)
endif()
# ------------------------------------------------------------------
# MOD TEST
# ------------------------------------------------------------------
add_executable(mod_test.out
  src/ModTest.cpp
  src/ModManager.cpp
)

target_include_directories(mod_test.out
  PRIVATE include
)

target_link_libraries(mod_test.out
  PRIVATE GTest::gtest
  PRIVATE GTest::gtest_main
  PRIVATE GTest::gmock
  PRIVATE nlohmann_json::nlohmann_json
)
if (CMAKE_CXX_COMPILER_ID STREQUAL "GNU" AND
    CMAKE_CXX_COMPILER_VERSION VERSION_LESS 9.0)
    target_link_libraries(mod_test.out PRIVATE stdc++fs)
endif()
# ------------------------------------------------------------------
# INIT DATA 
# ------------------------------------------------------------------
add_executable(init_data.out
  src/InitalizeData.cpp
)
target_link_libraries(init_data.out
  PRIVATE nlohmann_json::nlohmann_json
)
target_include_directories(init_data.out
  PRIVATE include
)

if (CMAKE_CXX_COMPILER_ID STREQUAL "GNU" AND
    CMAKE_CXX_COMPILER_VERSION VERSION_LESS 9.0)
    target_link_libraries(init_data.out PRIVATE stdc++fs)
endif()

# ------------------------------------------------------------------
# GAME TEST
# ------------------------------------------------------------------
add_executable(game_test.out
  src/GameStorage.cpp
  src/GameTest.cpp
)

target_include_directories(game_test.out
  PRIVATE include
)

target_link_libraries(game_test.out
  PRIVATE GTest::gtest
  PRIVATE GTest::gtest_main
  PRIVATE GTest::gmock
  PRIVATE nlohmann_json::nlohmann_json
)
if (CMAKE_CXX_COMPILER_ID STREQUAL "GNU" AND
    CMAKE_CXX_COMPILER_VERSION VERSION_LESS 9.0)
    target_link_libraries(game_test.out PRIVATE stdc++fs)
endif()
