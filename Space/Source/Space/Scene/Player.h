#pragma once

#include "Space/Scene/Camera.h"

namespace Space
{
    class Player
    {
    public:
        Player();

        static Player& Get() { return *s_Instance; }
        static Camera& GetCamera() { return *s_Camera; }
    private:
        glm::vec3 m_Position;
    private:
        static Player* s_Instance;
        static Camera* s_Camera;
    };
}
