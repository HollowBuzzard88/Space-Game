#include "SP_pch.h"
#include "Space/Layers/Planet/PlanetLayer.h"

#include "Space/Core/Application.h"
#include "Space/Core/Core.h"
#include "Space/Core/Time.h"

#include "Space/Rendering/Renderer.h"

namespace Space
{
    PlanetLayer::PlanetLayer()
    {
    }

    void PlanetLayer::OnAttach()
    {
        m_Renderer = Application::Get().GetRenderer();
        if (!m_Renderer)
        {
            SP_CORE_ERROR("Renderer was unable to initalize.");
            return;
        }
    }

    void PlanetLayer::OnUpdate()
    {
        
    }

    void PlanetLayer::OnEvent(Event& e)
    {

    }

    void PlanetLayer::OnDetach()
    {
    }
}
