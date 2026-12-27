bool debug = false;

#include <iostream>

#include "Renderer.h"
#include "Window.h"

int main(int argc, char* argv[]) {
    int width = 800,height = 600, monitor = 0;
    bool fullscreen = false;
    for (int i = 1; i <argc;i++) {
        if (argv[i] == std::string("--width") || argv[i] == std::string("-w")) {
            width = std::stoi(argv[i+1]);
        }
        else if (argv[i] == std::string("--height") || argv[i] == std::string("-h")) {
            height = std::stoi(argv[i+1]);
        }
        else if (argv[i] == std::string("--debug") || argv[i] == std::string("-d")) {
            debug = true;
        }
        else if (argv[i] == std::string("--fullscreen") || argv[i] == std::string("-f")) {
            fullscreen = true;
        }else if (argv[i] == std::string("--monitor") || argv[i] == std::string("-m")) {
            monitor = std::stoi(argv[i+1]);
        }
    }
    Engine::Window window("Gayme", width, height, monitor, fullscreen);
    Engine::Renderer renderer(&window, "shader.vert.glsl", "shader.frag.glsl");

    while (window.windowRunning()) {
        window.pollEvents();

        renderer.startFrame();

        renderer.endFrame();
    }

    return 0;
}