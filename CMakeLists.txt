cmake_minimum_required(VERSION 4.0)
project(Gayme)

set(CMAKE_CXX_STANDARD 20)

add_subdirectory(lib/AG_Engine)

find_package(Vulkan REQUIRED COMPONENTS shaderc_combined)

target_include_directories(VulkanProjectV2 PUBLIC
        VulkanProjectV2_INCLUDE_DIRS
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)



add_executable(Gayme
        #source
        src/main.cpp
        src/Window.cpp
        src/Renderer.cpp
        src/RenderComponent.cpp
        src/Entity.cpp
        src/Model.cpp
        src/Texture.cpp
        src/MVP.cpp
        src/Shading.cpp
        src/Collision.cpp
        src/AABB_2D.cpp

        #headers
        include/Window.h
        include/Renderer.h
        include/Component.h
        include/Entity.h
        include/Model.h
        include/RenderComponent.h
        include/Texture.h
        include/MVP.h
        include/Shading.h
        include/Collision.h
        include/AABB_2D.h
)

target_link_libraries(Gayme PRIVATE VulkanProjectV2 Vulkan::shaderc_combined)
target_compile_definitions(Gayme PRIVATE VULKAN_HPP_NO_EXCEPTIONS)
if(MSVC)
    target_link_options(${PROJECT_NAME} PRIVATE "/ignore:4099")
endif()