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


        #headers
        include/Window.h
        include/Renderer.h
)

target_link_libraries(Gayme PRIVATE VulkanProjectV2 Vulkan::shaderc_combined)

if(MSVC)
    target_link_options(${PROJECT_NAME} PRIVATE "/ignore:4099")
endif()