cmake_minimum_required(VERSION 3.10)
project(maze_3D_cvision VERSION 1.0 LANGUAGES CXX)
list(APPEND CMAKE_PREFIX_PATH "/opt/homebrew")

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 1. --- Dependencies ---
find_package(SFML 2.6 COMPONENTS graphics window system audio REQUIRED)
find_package(spdlog REQUIRED)
find_package(fmt REQUIRED)
find_package(yaml-cpp REQUIRED)

# --- Added Python Support ---
find_package(Python3 COMPONENTS Development Interpreter REQUIRED)

# 2. --- Source Files ---
set(RUN_SOURCES
    src/main.cpp
    src/game/globals/globals.cpp
    src/game/core/game.cpp
    src/game/physics/physics.cpp
    src/game/camera/window.cpp
    src/game/utils/utils.cpp
    src/game/scenes/scenes.cpp
    src/game/vision/vision.cpp
    assets/sprites/sprites.cpp
    assets/fonts/fonts.cpp
    assets/sound/sound.cpp
    assets/tiles/tiles.cpp
    logging/log.cpp
)

# 3. --- Executable Target ---
add_executable(run ${RUN_SOURCES})

# 4. --- Include Directories ---
target_include_directories(run PRIVATE
    ./src
    ./src/game/core
    ./src/game/camera
    ./src/game/globals
    ./src/game/physics
    ./src/game/scenes
    ./src/game/utils
    ./src/game/vision
    ./assets
    ./assets/fonts
    ./assets/sound
    ./assets/tiles
    ./assets/sprites
    ./logging
    ${Python3_INCLUDE_DIRS} # Added Python headers
)

# 5. --- Link Libraries ---
target_link_libraries(run PRIVATE
    sfml-graphics
    sfml-window
    sfml-system
    sfml-audio
    spdlog::spdlog
    fmt::fmt
    yaml-cpp::yaml-cpp
    Python3::Python # Added Python library
)

# 6. --- Copy Config & Python Files ---
add_custom_command(TARGET run POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E make_directory $<TARGET_FILE_DIR:run>/config
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        ${CMAKE_CURRENT_SOURCE_DIR}/src/game/globals/config.yaml
        $<TARGET_FILE_DIR:run>/config/config.yaml

    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        ${CMAKE_CURRENT_SOURCE_DIR}/src/game/vision/vision.py 
        $<TARGET_FILE_DIR:run>/vision.py
        
    COMMENT "Copying config and Python script to build directory..."
)

# Copy the game assets into the build folder and create the folder for log files
add_custom_command(TARGET run POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_CURRENT_SOURCE_DIR}/assets
        $<TARGET_FILE_DIR:run>/assets
    COMMAND ${CMAKE_COMMAND} -E make_directory $<TARGET_FILE_DIR:run>/logging/loggingFiles
    COMMENT "Syncing assets to build directory..."
)