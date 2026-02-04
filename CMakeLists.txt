cmake_minimum_required(VERSION 3.14) #
project(MyProjectName VERSION 1.0.0 LANGUAGES CXX) #

# add_executable(MyProjectExecutable src/test.cpp) #

# Optional: specify C++ standard
# set_target_properties(MyProjectExecutable PROPERTIES CXX_STANDARD 17 CXX_STANDARD_REQUIRED ON)


# Terminal UI Cmake
add_subdirectory(external/ftxui)
 
add_executable(test src/test.cpp)
target_link_libraries(test
  PRIVATE ftxui::screen
  PRIVATE ftxui::dom
  PRIVATE ftxui::component
)
