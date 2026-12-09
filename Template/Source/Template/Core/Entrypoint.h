#pragma once

#include "Template/Core/Application.h"
#include "Template/Core/AssetManager.h"
#include "Template/Core/Log.h"

#include <filesystem>

int main(int argc, char const *argv[])
{
    CL_CORE_WARN("Make sure to change the stuff in 'Core/Entrypoint.h'");

    Template::Log::Init();
    Template::AssetManager("Insert your Asset Directory here");
    CL_CORE_INFO("Initialized AssetManager");

    Template::Application* app = new Template::Application();
    CL_CORE_INFO("Initialized Application");
    
    app->Run();

    delete app;

    return 0;
}
