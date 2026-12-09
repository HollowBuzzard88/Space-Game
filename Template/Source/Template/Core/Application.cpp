#include "pch.h"
#include "Template/Core/Application.h"
#include "Template/Core/Time.h"

#include "Template/Rendering/Renderer.h"

// Include Entrypoint so that C++ recognizes it
#include "Entrypoint.h"

namespace Template
{
    Application* Application::s_Instance = nullptr;

    Application::Application()
    {
        s_Instance = this;

        WindowProps props("Window", 1280, 720);
        m_Window = std::unique_ptr<Window>(Window::Create(props));
        m_Window->SetEventCallback(BIND_EVENT_FN(Application::OnEvent));

        m_Renderer = std::make_shared<Renderer>();
    }

    Application::~Application()
    {
    }

    void Application::OnEvent(Event &e)
    {
        EventDispatcher dispatcher(e);
        dispatcher.Dispatch<WindowCloseEvent>(BIND_EVENT_FN(Application::OnWindowClose));
        dispatcher.Dispatch<WindowResizeEvent>(BIND_EVENT_FN(Application::OnWindowResize));
    }

    void Application::Run()
    {
        // Initialize Rendering
        m_Renderer->Init();

        // Enable VSync so that the GPU doesn't execute shaders unnecessarily
        m_Window->SetVSync(true);

        while (m_Running)
        {
            glm::mat4 projection = glm::ortho(0.0f, (float)m_Window->GetWidth(), 0.0f, (float)m_Window->GetHeight(), -1.0f, 1.0f);
            glm::mat4 view = glm::mat4(1.0f);
            m_Renderer->BeginScene(projection * view);

			for (Layer* layer : m_LayerStack)
				layer->OnUpdate();

            m_Renderer->EndScene(m_LayerStack);

            m_Window->OnUpdate();

            Time::Update();
        }

        m_Renderer->Shutdown();
    }

    bool Application::OnWindowClose(WindowCloseEvent& e)
    {
        m_Running = false;
        return true;
    }

    bool Application::OnWindowResize(WindowResizeEvent &e)
    {
        m_Renderer->OnWindowResize(e.GetWidth(), e.GetHeight());
        return false;
    }
}
