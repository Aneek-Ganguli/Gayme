//
// Created by Reall on 26-Dec-26.
//

#include <core/Window.hpp>

#include "Window.h"

using namespace Engine;

Window::Window(std::string title, int width, int height, int windowNum,bool fullscreen)
:window(width, height, title.c_str(), windowNum, fullscreen),
 logger(window.getInstance()),
 physicalDevice(window.getInstance()),
 device(),
 queue(&physicalDevice.physicalDevice, &device)
{

}

Window::~Window() {
    device.cleanUp();
    logger.cleanUp(window.getInstance());
    window.cleanUp();
}