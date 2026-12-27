//
// Created by Reall on 26-Dec-26.
//

#ifndef GAYME_WINDOW_H
#define GAYME_WINDOW_H

#include <core/Window.hpp>
#include <core/Device.hpp>
#include <core/Queue.hpp>


namespace Engine{
    class Window {
    public:
        Window(std::string title, int width, int height, int windowNum = 0, bool fullscreen = false);
        AG_EngineV2::Core::Window* getWindow(){return  &window;};
        ~Window();
        bool windowRunning(){return window.isWindowOpen();};
        void pollEvents(){window.pollEvents();};
        vk::detail::DispatchLoaderDynamic getDLDI(){return logger.dldi;};
        AG_EngineV2::Core::PhysicalDevice* getPhysicalDevice(){return &physicalDevice;};
        AG_EngineV2::Core::Device* getDevice(){return &device;};
        AG_EngineV2::Core::Queue* getQueue(){return &queue;};
        vk::Instance getInstance(){return window.getInstance();};
    private:
        AG_EngineV2::Core::Window window;
        AG_EngineV2::Core::Logger logger;
        AG_EngineV2::Core::PhysicalDevice physicalDevice;
        AG_EngineV2::Core::Device device;
        AG_EngineV2::Core::Queue queue;
    };
}


#endif //GAYME_WINDOW_H