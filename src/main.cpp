#include "AABB_2D.h"
#include "Collision.h"
#include "Shading.h"
#include "ext/matrix_clip_space.hpp"
#include "ext/matrix_transform.hpp"
bool debug = false;

#include <iostream>

#include "Entity.h"
#include "MVP.h"
#include "Texture.h"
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

    Engine::Model model = Engine::loadModel("Untitled3.glb");


    auto render = std::make_unique<Engine::RenderComponent>(entity.id,model, &renderer, &window);

    auto texture = std::make_unique<Engine::Texture>(render->renderComponentId, Engine::imageIds++,"img.png", false,&window);

    render->add(std::move(texture));

    Engine::MVPData mvp;
    mvp.model = glm::mat4(1.0f);
    mvp.view = glm::lookAt(glm::vec3(0.0f, 0.0f, 5.0f), glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 1.0f, 0.0f));
    mvp.projection = glm::perspective(glm::radians(45.0f), (float)width / (float)height, 0.1f, 100.0f);
    auto MVP = std::make_unique<Engine::MVP>(entity.id, mvp, &window);

    Engine::ShadingData shadingData;
    shadingData.enable = vk::True;
    shadingData.ambientLightColor = glm::vec4(0.1f, 0.1f, 0.1f, 1.0f);
    shadingData.lightPos = glm::vec3(1.0f, 1.0f, 1.0f);
    shadingData.lightColor = glm::vec4(1.0f, 1.0f, 1.0f, 1.0f);

    auto shading = std::make_unique<Engine::Shading>(render->renderComponentId, shadingData, &renderer, &window);
    render->add(std::move(shading));

    auto collision = std::make_unique<Engine::Collision>();
    collision->shape = std::make_unique<Engine::AABB_2D>(glm::vec2(0,0), glm::vec2(80,80));

    std::cout << collision->checkCollision(std::make_unique<Engine::AABB_2D>(glm::vec2(0,0), glm::vec2(20,20))) << std::endl;

    entity.add(std::move(render));
    entity.add(std::move(MVP));

    Engine::entityList.push_back(&entity);

    while (window.windowRunning()) {
        window.pollEvents();

        renderer.startFrame();

        renderer.render();

        renderer.endFrame();
    }

    return 0;
}