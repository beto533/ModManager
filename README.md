[![Review Assignment Due Date](https://classroom.github.com/assets/deadline-readme-button-22041afd0340ce965d47ae6ef1cefeee28c7c493a6346c4f15d667ab976d596c.svg)](https://classroom.github.com/a/xLkBlQ7x)
[![Open in Codespaces](https://classroom.github.com/assets/launch-codespace-2972f46106e565e64193e422d61a12cf1da4916b45550586e14ef0a7c637dd04.svg)](https://classroom.github.com/open-in-codespaces?assignment_repo_id=22350387)
# Mod-Manager
 
 > Authors: [Kenneth Ross](https://github.com/Kenneth-Ross)    [Griffin Ling](https://github.com/gling3787)    [Yosh Estrada](https://github.com/Blame-Lazarus)    [Alberto Robles-Sierra](https://github.com/beto533)

## Project Description
A universal mod manager for any game. Just like any software package manager our Mod Manager will track mod dependencies,  version tracking, create mod playlists, and will have an explorable page for mods.   
    
As gaming enthusiasts and software engineers; we would like to bring the gaming community together to make modding games much more accessible. We will be doing this entirely in C++.

We will take the perspective of a mod creator who wants to upload mods to the gaming community; with mod versions, and dependancies. 

We will also take the perspective of a gamer who wants to create playlists of mods for their game that will load and unload mods at will. They will also have an easier time with mod dependencies. If one mod requires another; our program can track those mods down. 

## Features
- Game Configuration System
- Mod Installation
- Enable/Disable Mods
- Dependency Checking
- Version Tracking
- Profiles/Playlists

## Technology
- Entirely written in C++
- Input the Game information/path
- Output Logs/Diagnostic file that displays mod installation status
- Game configuration stored in JSON File
- Mod Storage Database is an I/O JSON File

## Class UML Diagram
<img src="images/classdiagram.png" alt="UML Diagram" width="500" height="auto">
The AppManager class integrates the ModManager, GameStorage and ProfileManager classes to work together.
The GameStorage class is in charge of creating a games.json file, which contains all of our registered games. This class is able to read the file and update, remove, and add games. 
The ModManager class is in charge of creating a mods.json file, which contains all of our registered mods. This class is able to read the file and update, remove, and add mods. 
The Profile class defines a specific configuration for a game, identified by a unique name. It encapsulates a list of Mod objects associated with this  configuration. This profile's details are  managed through a dedicated JSON file.
The ProfileManager class does the overall management of multiple profiles. It enables operations such as creating new profiles, listing existing ones, and switching the active profile. Any modifications to mods are routed through the ProfileManager to the currently selected Profile.

SOLID Principles being followed:
SRP: Follows SRP since each class manages its own domain, games, mods, profiles and AppManager doesn't have any internal logic, just coordinates the three classes together.
OCP: We can extend our program by adding new manager/functionalities without modyfing AppManager.
We applied these principles by creating the AppManager class, which integrates our games, mods, and profiles classes together without issues. This is better for our code also because it will allow us to add future functionality without having conflicts with the other classes.

## UI Diagram
<img src="images/ui_diagram.png" alt="ui diagram" width="500" height="auto">
Our UI diagram is pretty straight forward with a login screen which then loads up the game library. From there you can pick or change the game which proceeds to the dashboard that has the mod library and the settings as well. It will have an installation screen as well as logs/diagnostics. Then you can launch the game.

## Screen layouts

### 1) Login screen where the user or creator signs in.
<img src="images/Login_screen.jpg" alt="Login Screen" width="300" height="auto">

---

### 2) Game selection where the user picks the game to mod
<img src="images/Game_selection.jpg" alt="Game Selection Screen" width="300" height="auto">

---

### 3) Dashboard to access game related functions
<img src="images/Dashboard.png" alt="Dashboard Screen" width="300" height="auto">

---

### 4) Setting function to customize the program
<img src="images/Settings.jpg" alt="Settings Screen" width="300" height="auto">

---

### 5) Mod library with lists of mods available and installed to make changes
<img src="images/Game_library.jpg" alt="Mod Library Screen" width="300" height="auto">

---

### 6) Installation screen to show installation progress
<img src="images/Installation_screen.jpg" alt="Installation Screen" width="300" height="auto">

---

### 7) Logs/Diagnostics screen to show the end result of a failed installation
<img src="images/Logs_diagnostics.png" alt="Log Screen" width="300" height="auto">

---

### 8) Logs/Diagnostics screen to show the end result of a succesful installation
<img src="images/Logs_diagnostics_2.jpg" alt="Log Screen" width="300" height="auto">

---

 > ## Final deliverable
 > All group members will give a demo to the reader during lab time. ou should schedule your demo on Calendly with the same reader who took your second scrum meeting. The reader will check the demo and the project GitHub repository and ask a few questions to all the team members. 
 > Before the demo, you should do the following:
 > * Complete the sections below (i.e. Screenshots, Installation/Usage, Testing)
 > * Plan one more sprint (that you will not necessarily complete before the end of the quarter). Your In-progress and In-testing columns should be empty (you are not doing more work currently) but your TODO column should have a full sprint plan in it as you have done before. This should include any known bugs (there should be some) or new features you would like to add. These should appear as issues/cards on your Project board.
 > * Make sure your README file and Project board are up-to-date reflecting the current status of your project (e.g. any changes that you have made during the project such as changes to your class diagram). Previous versions should still be visible through your commit history.
>  * Each team member should also submit the Peer Evaluation Form on Canvas for this final phase. In this form, you need to fill in the names of all team members, the percentage of work contributed by each member for the final phase, and a description of their contributions. Remember that each team member should submit the form individually.
 
 ## Screenshots
 > Screenshots of the input/output after running your application
 ## Installation/Usage
 > Instructions on installing and running your application
 ## Testing
 > How was your project tested/validated? If you used CI, you should have a "build passing" badge in this README.
 
