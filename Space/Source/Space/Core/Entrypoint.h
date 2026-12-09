#pragma once

#include "Space/Core/Application.h"
#include "Space/Core/AssetManager.h"
#include "Space/Core/Log.h"

#include <filesystem>

int main(int argc, char const *argv[])
{
    CL_CORE_WARN("Make sure to change the stuff in 'Core/Entrypoint.h'");

    Space::Log::Init();
    Space::AssetManager("Insert your Asset Directory here");
    CL_CORE_INFO("Initialized AssetManager");

    Space::Application* app = new Space::Application();
    CL_CORE_INFO("Initialized Application");
    
    app->Run();

    delete app;

    return 0;
}
