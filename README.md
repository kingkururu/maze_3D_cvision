# 3D Maze Game (Updated with Computer Vision)

A 3D maze game built with C++ and SFML, featuring Computer Vision gesture-based input, A* pathfinding, and a custom raycasting engine. This project extends traditional keyboard-based navigation by using real-time hand tracking to control movement and orientation.

<img width="997" height="488" alt="Image" src="https://github.com/user-attachments/assets/407ee617-9dd3-4170-aa46-f8f1a3ce445a" />

<img width="997" height="484" alt="Image" src="https://github.com/user-attachments/assets/e9b9fa7d-2057-4456-8da9-91252695fad2" />

<img width="1002" height="488" alt="Image" src="https://github.com/user-attachments/assets/e69997c4-8f57-47b1-a953-25d62ae7ff8d" />

<img width="998" height="485" alt="Image" src="https://github.com/user-attachments/assets/874a40d3-eeb9-4ece-87b1-ca39363684fa" />

<img width="997" height="487" alt="Image" src="https://github.com/user-attachments/assets/fbf6b104-7f38-4c6b-b6e6-e8335b2f7ccf" />

## Features

- **Procedural Maze Generation**: Random maze creation using Depth-First Search and Prim's algorithms
- **3D Raycasting Rendering**: Immersive 3D perspective from 2D maze data
- **Auto-Navigation**: Computer-guided movement with "Navigate Maze" functionality via A* algorithm
- **Real-time Path Visualization**: Visual representation of calculated paths
- **Performance Optimized**: Efficient maze generation and pathfinding algorithms
- **File I/O Integration**: Save and load maze configurations
- **Gesture Control System**: Use your hands to navigate the maze via OpenCV and MediaPipe.
  
## Controls

- **W/thumbs up**: Move forward
- **S/thumbs down**: Move backward  
- **A/thumbs up left**: Rotate camera left / turn player left
- **D/thumbs up right**: Rotate camera right / turn player right
- **M** (hold): Show the full maze map
- **Navigate Maze button** (click): Let A* walk the player to the goal
- **Q** in the webcam window: Stop gesture tracking
  
## Project Structure

```
/maze_3D_cvision
│
├── src/                      # Source files
│   ├── main.cpp              # Main entry point of the game
│   └── game/                 # Core engine functionalities
│       ├── globals/          # Constants, flags and config.yaml (game settings)
│       ├── core/             # Game loop and state management
│       ├── physics/          # Physics, collision detection, raycasting, A* navigation
│       ├── camera/           # Window and view management
│       ├── utils/            # Utility functions
│       ├── vision/           # Hand gesture recognition (vision.py)
│       └── scenes/           # Scene management
│
├── assets/                   # Game assets
│   ├── fonts/                # Text files and sources
│   ├── sound/                # Sound effects and music
│   ├── tiles/                # Tiles and tilemaps
│   └── sprites/              # Sprite images
│
├── logging/                  # Logging system
│
├── CMakeLists.txt            # Build instructions
└── README.md                 # Project documentation
```
### Prerequisites
- **Compiler**: clang++ or g++ with C++17 support
- **CMake** 3.10 or newer
- **SFML 2.6**, **yaml-cpp**, **spdlog**, **fmt**
- **Python 3.12** (not 3.13 or newer) with **MediaPipe 0.10.15** and **OpenCV**, only needed for gesture control. The game still runs with the keyboard without it.

## Building & Running

### 1. Clone the repository
```bash
git clone https://github.com/kingkururu/maze_3D_cvision
cd maze_3D_cvision
```

### 2. Install dependencies

macOS (Homebrew):
```bash
brew update
brew install cmake python@3.12 sfml@2 yaml-cpp fmt spdlog
```

Ubuntu / Debian:
```bash
sudo apt install cmake g++ libsfml-dev libyaml-cpp-dev libspdlog-dev libfmt-dev python3-dev python3-venv
```

### 3. Set up Python for gesture control (in the repository root)
```bash
python3.12 -m venv .venv
source .venv/bin/activate
python --version                 # must print Python 3.12.x
pip install mediapipe==0.10.15
python -c "import mediapipe as mp; print(mp.__version__, mp.solutions.hands)"   # check: no error
```
Use exactly Python 3.12 and MediaPipe 0.10.15. Newer MediaPipe releases removed the `mp.solutions` API that `vision.py` uses, and pip installs one of those if the venv uses Python 3.13 or newer.

### 4. Build (from the repository root, the folder that contains `CMakeLists.txt`)
```bash
mkdir build && cd build
# macOS: sfml@2 is keg-only, so point CMake at it
cmake -DCMAKE_PREFIX_PATH="/opt/homebrew/opt/sfml@2;/opt/homebrew" ..
# Linux: just run "cmake .."
make
```

You only need to create the build folder and run `cmake` once. After changing code, just run `make` again inside `build/`.

### 5. Run (from inside the build folder)
```bash
./run
```
The build copies `config/`, `assets/` and `vision.py` next to the `run` executable, so always start it from `build/`.
The game finds the `.venv` in the repository root automatically. Logs are written to `build/logging/loggingFiles/`.

On the first run, macOS asks whether Terminal may use the camera. Allow it, or turn it on later in
System Settings → Privacy & Security → Camera.

### Clean the build
```bash
make clean        # or delete the build folder from the repository root: rm -rf build
```

### Troubleshooting
| Problem | Fix |
|---|---|
| `make: *** No targets specified and no makefile found` or `does not appear to contain CMakeLists.txt` | You are in a nested `build/build` folder. Go back to the repository root (`ls` shows `CMakeLists.txt`), run `rm -rf build`, then repeat step 4. |
| `AttributeError: module 'mediapipe' has no attribute 'solutions'` | Your MediaPipe is too new. Recreate the venv with Python 3.12 and `mediapipe==0.10.15` (step 3). |
| Gestures do nothing, no webcam window | Check camera permission for Terminal, and that `.venv` is in the repository root. |
| `TSM AdjustCapsLockLED...` message on macOS | Harmless system message; ignore it. |

## Assets Credits

- **Music**: [Game Background](https://pixabay.com/music/video-games-game-background-1-321720/) from Pixabay
- **Pixel font**: [LLPixel Font](https://www.dafont.com/llpixel.font)
- **Graphics**: Custom artwork created using Canva and Canva AI
- **Framework**: Built using the Custom SFML Game Framework https://github.com/kingkururu/sfml_game_template/edit/main/README.md

## Tools Used
- **SFML**: https://github.com/SFML/SFML 
- **Yaml-cpp**: https://github.com/jbeder/yaml-cpp
- **Spdlog**: https://github.com/gabime/spdlog 
- **FMT**: https://github.com/fmtlib/fmt
- **OpenCV**: https://github.com/opencv/opencv 
- **MediaPipe**: https://github.com/topics/mediapipe 
