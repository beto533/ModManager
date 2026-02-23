cmake_minimum_required(VERSION 3.14)
project(ModManager VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
# add_executable(MyProjectExecutable src/test.cpp) #

# Optional: specify C++ standard
# set_target_properties(MyProjectExecutable PROPERTIES CXX_STANDARD 17 CXX_STANDARD_REQUIRED ON)
set(JSON_BuildTests OFF CACHE INTERNAL "")

# Terminal UI Cmake
add_subdirectory(external/ftxui)
add_subdirectory(external/json) 
add_executable(test src/test.cpp)

add_executable(profile src/profile.cpp)
target_link_libraries(profile
  PRIVATE nlohmann_json::nlohmann_json
)

target_link_libraries(test
PRIVATE ftxui::screen
PRIVATE ftxui::dom
PRIVATE ftxui::component
)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(JSON_BuildTests OFF CACHE INTERNAL "")

# Terminal UI && JSON 
add_subdirectory(external/ftxui)
add_subdirectory(external/json) 

# Executables
add_executable(test 
  src/test.cpp
  src/GameStorage.cpp
)

target_include_directories(test
  PRIVATE include
)

#target_link_libraries(profile
#  PRIVATE nlohmann_json::nlohmann_json
target_link_libraries(test
PRIVATE ftxui::screen
PRIVATE ftxui::dom
PRIVATE ftxui::component
PRIVATE nlohmann_json::nlohmann_json
)