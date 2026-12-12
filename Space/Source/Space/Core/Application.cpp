#include "SP_pch.h"
#include "Space/Core/Application.h"
#include "Space/Core/Time.h"

#include "Space/Commands/CommandHandler.h"

#include "Space/Rendering/Renderer.h"
#include "Space/Scene/Player.h"

// Include Entrypoint so that C++ recognizes it
#include "Entrypoint.h"

namespace Space
{
    Application* Application::s_Instance = nullptr;

    Application::Application()
    {
        s_Instance = this;

        WindowProps props("Window", 1280, 720);
        m_Window = std::unique_ptr<Window>(Window::Create(props));
        m_Window->SetEventCallback(SP_BIND_EVENT_FN(Application::OnEvent));

        m_Renderer = std::make_shared<Renderer>();


        m_GUILayer = new GUILayer();

        m_LayerStack.PushOverlay(m_GUILayer);

        // Initialize a local Player so it can be statically accessed
        Player player;
    }

    Application::~Application()
    {
    }

    void Application::OnEvent(Event &e)
    {
        EventDispatcher dispatcher(e);
        dispatcher.Dispatch<WindowCloseEvent>(SP_BIND_EVENT_FN(Application::OnWindowClose));
        dispatcher.Dispatch<WindowResizeEvent>(SP_BIND_EVENT_FN(Application::OnWindowResize));
    }

    void Application::Run()
    {
        CommandHandler::Init();

        // Initialize Rendering
        m_Renderer->Init();

        // Enable VSync so that the GPU doesn't execute shaders unnecessarily
        m_Window->SetVSync(true);

        while (m_Running)
        {
            glm::mat4 perspective = Player::Get().GetCamera().GetPerspective(m_Window->GetHeight(), m_Window->GetWidth());
            glm::mat4 ortho = glm::ortho(0.0f, (float)m_Window->GetWidth(), 0.0f, (float)m_Window->GetHeight());
            m_Renderer->BeginScene(perspective, ortho);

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
