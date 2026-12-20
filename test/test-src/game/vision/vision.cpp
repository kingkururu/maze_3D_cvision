#include "vision.hpp"

void VisionSystem::initializeVisionSystem() {
    // The venv is created in the repository root, but the game is normally started from build/
    std::string python = "python3";
    if (std::filesystem::exists("./.venv/bin/python")) python = "./.venv/bin/python";
    else if (std::filesystem::exists("../.venv/bin/python")) python = "../.venv/bin/python";

    visionPipe = popen((python + " ./vision.py").c_str(), "r");
    if (!visionPipe) {
        log_warning("Failed to start vision.py; gesture control disabled");
        return;
    }
    {
        // Get the file descriptor for the pipe
        int fd = fileno(visionPipe);
        // Set it to non-blocking mode
        int flags = fcntl(fd, F_GETFL, 0);
        fcntl(fd, F_SETFL, flags | O_NONBLOCK);
    }
}

void VisionSystem::getVisionInput() {
    if (!visionPipe) return;

    char buffer[128];
    std::string latest;

    // Drain everything that is available so input does not lag behind the camera, keep the newest line
    while (fgets(buffer, sizeof(buffer), visionPipe) != NULL) {
        latest = buffer;
    }
    if (feof(visionPipe)) { // vision script exited: stop reading and release keys
        FlagSystem::flagEvents.cv_allDirectionKeyReleased();
        cleanupVisionSystem();
        return;
    }
    clearerr(visionPipe); // non-blocking read sets the error flag (EAGAIN) when no data is ready

    if (!latest.empty()) {
        try {
            std::string str(latest);
            // Quick cleanup of whitespace/newlines
            str.erase(std::remove_if(str.begin(), str.end(), ::isspace), str.end());

            if (str.empty()) return;

            int gesture = std::stoi(str);
            FlagSystem::flagEvents.cv_allDirectionKeyReleased(); // only the newest gesture is active

            // Update your Game State here instead of just printing
            switch(gesture) {
                case 1: 
                    FlagSystem::flagEvents.cv_wPressed = true; 
                    break;
                case 2: 
                    FlagSystem::flagEvents.cv_sPressed = true; 
                    break;
                case 3:
                    FlagSystem::flagEvents.cv_aPressed = true; 
                    break;
                case 4: 
                    FlagSystem::flagEvents.cv_dPressed = true; 
                    break;
                case 5:                   
                    FlagSystem::flagEvents.cv_allDirectionKeyReleased();
                    break;
                default: 
                    FlagSystem::flagEvents.cv_allDirectionKeyReleased();
                    break;
            }

        } catch (const std::exception& e) {
            log_error("Error parsing vision input: " + std::string(e.what()));
        }
    }
}

void VisionSystem::cleanupVisionSystem() {
    if (visionPipe) {
        pclose(visionPipe);
        visionPipe = nullptr;
    }
}