#pragma once

#include "Template/Core/Window.h"
#include "Template/Core/LayerStack.h"

#include "Template/Events/Event.h"
#include "Template/Events/ApplicationEvent.h"

namespace Template
{
    class Renderer;

    class Application
    {
    public:
        Application();
        ~Application();

        void Run();

        void OnEvent(Event &e);

        inline static Application& Get() { return *s_Instance; }
        inline Window& GetWindow() { return *m_Window; }
        inline std::shared_ptr<Renderer> GetRenderer() { return m_Renderer; }

        inline void Shutdown() { m_Running = false; }
    private:
        bool OnWindowClose(WindowCloseEvent& e);
        bool OnWindowResize(WindowResizeEvent& e);
    private:
        std::unique_ptr<Window> m_Window = nullptr;
        std::shared_ptr<Renderer> m_Renderer = nullptr;

        bool m_Running = true;

        LayerStack m_LayerStack;
    private:
        static Application* s_Instance;
    };
}
