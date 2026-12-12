#include "SP_pch.h"
#include "Space/Scene/Player.h"

Space::Player* Space::Player::s_Instance = nullptr;
Space::Camera* Space::Player::s_Camera = nullptr;

namespace Space
{
    Player::Player()
        : m_Position(0.0f)
    {
        s_Instance = this;

        s_Camera = new Camera();
        s_Camera->SetPosition(m_Position);
    }
}
