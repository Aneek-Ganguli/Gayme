#include "Entity.h"
#include "Texture.h"
bool debug = false;

#include <iostream>

#include "Renderer.h"
#include "Window.h"

int next_id = 0;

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

    Engine::Entity entity{next_id++};

    Engine::Model model = Engine::loadModel("Untitled2.glb");

    auto render = std::make_unique<Engine::RenderComponent>(entity.id,model, &renderer, &window);

    // entity.add(std::move(texture));
    entity.add(std::move(render));
    auto texture = std::make_unique<Engine::Texture>(entity.get<Engine::RenderComponent>()->renderComponentId, Engine::imageIds++,  "img.png", false, &window);
    entity.get<Engine::RenderComponent>()->add(std::move(texture));

    Engine::entityList.push_back(&entity);
    // for (auto& e : Engine::entityList) {
    //     std::cout << entity.id << std::endl;
    // }

    while (window.windowRunning()) {
        window.pollEvents();

        renderer.startFrame();

        renderer.render();

        renderer.endFrame();
    }

    return 0;
}