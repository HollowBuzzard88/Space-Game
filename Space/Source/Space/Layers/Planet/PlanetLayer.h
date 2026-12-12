#pragma once
#include "Space/Core/Layer.h"

#include "Space/Events/Event.h"
#include "Space/Events/ApplicationEvent.h"

namespace Space
{
    class Renderer;

    class PlanetLayer : public Layer
    {
    public:
        PlanetLayer();
        ~PlanetLayer() = default;

        virtual void OnAttach() override;
        virtual void OnDetach() override;
        virtual void OnUpdate() override;
        virtual void OnEvent(Event& e) override;
    private:
        std::shared_ptr<Renderer> m_Renderer;

        float m_LogYOffset = 0;
    };
}
