#pragma once

namespace Space
{
    class Camera
    {
    public:
        Camera();

        glm::mat4 GetViewMatrix() const { return glm::lookAt(m_Position, m_Position + m_Front, m_Up); }

        glm::mat4 GetProjectionMatrix(float viewWidth, float viewHeight) const { return GetProjectionMatrix(viewHeight / viewWidth); }
        glm::mat4 GetProjectionMatrix(float aspect) const { return glm::perspective(glm::radians(m_FOV), aspect, 0.1f, 100.0f); }

        glm::mat4 GetViewProjectionMatrix(float viewWidth, float viewHeight) const { return GetProjectionMatrix(viewHeight, viewWidth) * GetViewMatrix(); }
        glm::mat4 GetViewProjectionMatrix(float aspect) const { return GetProjectionMatrix(aspect) * GetViewMatrix(); }

        glm::mat4 GetPerspective(float viewWidth, float viewHeight) const { return glm::perspective(m_FOV, viewHeight / viewWidth, 0.01f, 100.0f); }
        glm::mat4 GetPerspective(float aspect) const { return glm::perspective(m_FOV, aspect, 0.01f, 100.0f); }

        float GetYaw() const { return m_Yaw; }
        float GetPitch() const { return m_Pitch; }


        void SetPosition(glm::vec3 position) { m_Position = position; UpdateCameraVectors(); }

        void OnMouseInput(float x, float y);
    private:
        glm::vec3 m_Position;
        glm::vec3 m_Forward;
        glm::vec3 m_Front;
        glm::vec3 m_Right;
        glm::vec3 m_Up;
        glm::vec3 m_WorldUp;

        float m_Yaw;
        float m_Pitch;
        float m_FOV = 75.0f;

        float m_MouseLastX;
        float m_MouseLastY;
        bool m_FirstMouseInput;

        float m_Sensitivity;

        void UpdateCameraVectors();
    };
}
