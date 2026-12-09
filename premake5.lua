require("C:/dev/premake-vscode/vscode")

workspace "Template"
    architecture "x64"

    configurations
    {
        "Debug",
        "Release",
        "Dist"
    }
    
    startproject "Template"

outputdir = "%{cfg.buildcfg}-%{cfg.system}-%{cfg.architecture}"

-- Include directories relative to root folder (solution directory)
IncludeDir = {}
IncludeDir["Glad"] = "Template/vendor/Glad/include"
IncludeDir["glm"] = "Template/vendor/glm"
IncludeDir["stb"] = "Template/vendor/stb"

include "Template/vendor/Glad"

project "Template"
    location "Template"
    kind "WindowedApp"
    language "C++"

    targetdir ("bin/" .. outputdir .. "/%{prj.name}")
    objdir ("bin-int/" .. outputdir .. "/%{prj.name}")

	pchheader "pch.h"
	pchsource "%{prj.name}/Source/pch.cpp"

    files
    {
        "%{prj.name}/Source/**.h",
        "%{prj.name}/Source/**.cpp",

		"%{IncludeDir.stb}/**.h",
		"%{IncludeDir.stb}/**.cpp"
    }

    includedirs
    {
        "%{prj.name}/Source",
        "%{IncludeDir.Glad}",
        "%{IncludeDir.glm}",
        "%{IncludeDir.stb}"
    }

    links
    {
        "opengl32.lib",
        "dwmapi.lib",
        
        "Glad"
    }

    filter "system:windows"
        defines "PLATFORM_WINDOWS"
        cppdialect "C++23"
        staticruntime "On"
        systemversion "latest"

        entrypoint "mainCRTStartup"

        buildoptions
        {
            "/utf-8"
        }

        defines
        {
        }
    filter "system:linux"
        defines "PLATFORM_LINUX"
    filter "system:macosx"
        defines "PLATFORM_MAC"

    filter "configurations:Debug"
        staticruntime "off"
        runtime "Debug"
        symbols "On"

        defines
        {
            "ENABLE_ASSERTS",
            "DEBUG"
        }

    filter "configurations:Release"
        staticruntime "off"
        runtime "Release"
        optimize "On"

        defines
        {
            "ENABLE_ASSERTS",
            "RELEASE"
        }

    filter "configurations:Dist"
        staticruntime "off"
        runtime "Release"
        optimize "On"

        defines "DIST"
