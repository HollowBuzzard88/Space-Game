#include "SP_pch.h"
#include "Space/Scene/Camera.h"

namespace Space
{
    Camera::Camera()
        : m_Position(0.0f),
        m_Forward(0.0f, 0.0f, -1.0f),
        m_Front(0.0f, 0.0f, -1.0f),
        m_Right(1.0f, 0.0f, 0.0f),
        m_Up(0.0f, 1.0f, 0.0f),
        m_WorldUp(0.0f, 1.0f, 0.0f),
        m_Yaw(-90.0f),
        m_Pitch(0.0f),
        m_MouseLastX(0.0f),
        m_MouseLastY(0.0f),
        m_FirstMouseInput(true),
        m_Sensitivity(0.1f)
    {
        UpdateCameraVectors();
    }

    void Space::Camera::OnMouseInput(float xPos, float yPos)
    {
        if (m_FirstMouseInput)
        {
            m_MouseLastX = xPos;
            m_MouseLastY = yPos;
            m_FirstMouseInput = false;
            return;
        }

        float xoffset = xPos - m_MouseLastX;
        float yoffset = m_MouseLastY - yPos; // reversed since y-coordinates go from bottom to top

        m_MouseLastX = xPos;
        m_MouseLastY = yPos;

        // Calculate new camera position
        xoffset *= m_Sensitivity;
        yoffset *= m_Sensitivity;

        m_Yaw += xoffset;
        m_Pitch += yoffset;

        // Cap the pitch so the camera isn't flipped
        if (m_Pitch > 89.9f)
            m_Pitch = 89.9f;
        if (m_Pitch < -89.9f)
            m_Pitch = -89.9f;

        // Update Front, Right and Up Vectors using the updated Euler angles
        UpdateCameraVectors();
    }

    void Camera::UpdateCameraVectors()
    {
        // Calculate the new Front vector
        glm::vec3 front;
        front.x = cos(glm::radians(m_Yaw)) * cos(glm::radians(m_Pitch));
        front.y = sin(glm::radians(m_Pitch));
        front.z = sin(glm::radians(m_Yaw)) * cos(glm::radians(m_Pitch));
        m_Front = glm::normalize(front);

        // Project Forward vector onto the ground plane to have consistent speed disregarding pitch
        m_Forward = glm::normalize(glm::vec3(m_Front.x, 0.0f, m_Front.z));

        // Also re-calculate the Right and Up vector
        m_Right = glm::normalize(glm::cross(m_Forward, m_WorldUp));
        m_Up    = glm::normalize(glm::cross(m_Right, m_Forward));
    }
}
