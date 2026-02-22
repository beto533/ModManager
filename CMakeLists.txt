cmake_minimum_required(VERSION 3.14) #
project(MyProjectName VERSION 1.0.0 LANGUAGES CXX) #

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Terminal UI Cmake
add_subdirectory(external/ftxui)
 
include(FetchContent)

FetchContent_Declare(
  json
  GIT_REPOSITORY https://github.com/nlohmann/json.git
  GIT_TAG v3.11.3
)

FetchContent_MakeAvailable(json)

add_executable(test 
  src/test.cpp
  src/GameStorage.cpp
)

target_include_directories(test
  PRIVATE include
)

target_link_libraries(test
  PRIVATE ftxui::screen
  PRIVATE ftxui::dom
  PRIVATE ftxui::component
  PRIVATE nlohmann_json::nlohmann_json
)
