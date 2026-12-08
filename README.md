# RL-Sandbox-Project

A framework for tabular Q-learning with an executable application, 
built as my first passion project in reinforcement learning. <br/>
It features a simple visual representation of the learning process, 
along with an interface for customizing the environment. <br/>
The code is written in modern C++ with the SFML graphics library. <br/> <br/>

<img width="959" height="563" alt="Preview" src="https://github.com/user-attachments/assets/815d4d81-5b87-4825-8dc3-3fdcd29b104c" />

## Features

- Real-time visual representation of the agent learning
- Interactive interface for customizing the environment
- Tabular Q-learning implementation

## Download

**Disclaimer:** The link works with Windows 64-bit only. <br/>
If you have a different operating system, follow the Build instructions instead.
<br/><br/>
Click the link to download a compiled version: <br/>
https://github.com/Wysafiel/RL-Sandbox-Project/releases/tag/Download

## Building

**Requires:**
- A C++17 compiler
- CMake 3.28+
- SFML 3.0
- Git

**Steps:** <br/>
Open the terminal and run:

```bash
git clone https://github.com/Wysafiel/RL-Sandbox-Project.git
cd RL-Sandbox-Project
cmake -B build
cmake --build build
```

# Specifics

The Algorithm is an implementation of the Q-Table Learning. </br>
It features a map-adaptive decayng epsilon to balance exploration and exploiting during the early and advanced stages. <br/>
The reward is computed through the Bellman Equation. <br/>
The training is asynchronous, to ensure the responsivness of the program even on large maps. </br>
The map is internally represented by a 2D array. <br/>
The algorithm, map-system, file-system and graphic are all handled independently. <br/>
All the classes are templated and most of the code is computed at compile-time.

# Extra

This project was made by an undergraduate with a passion for C++ and machine learning. <br/>
As I'll improve with coding, I'll make sure to optimize the code and update this page. <br/>
<br/>
To use the pre-made map of the picture above :
- run the application
- select 80 x 50 in the menu and click "Play"
- press "Shift" to access the File Menu
- type : "test" and click "Load"
- press "Tab" to leave the File Menu
