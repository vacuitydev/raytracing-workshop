#include "Camera.h"
#include <SDL3/SDL_mouse.h>
#include <SDL3/SDL_log.h>
#include <SDL3/SDL_keyboard.h>
#define GLM_ENABLE_EXPERIMENTAL 1
#include <glm/gtc/quaternion.hpp>
#include <glm/gtx/quaternion.hpp>

#include <glm/gtc/matrix_transform.hpp>
void Camera::Resize(uint32_t width, uint32_t height)
{
    if (width == m_ViewportWidth && height == m_ViewportHeight)
        return;

    m_ViewportWidth = width;
    m_ViewportHeight = height;

    RecalculateProjection();
    RecalculateRayDirections();
}
float Camera::GetRotationSpeed()
{
    return 0.01f;
}
void Camera::RecalculateProjection()
{
    m_Projection = glm::perspectiveFov(glm::radians(m_VerticalFOV), (float)m_ViewportWidth, (float)m_ViewportHeight, m_NearClip, m_FarClip);
    m_InverseProjection = glm::inverse(m_Projection);
}
void Camera::RecalculateRayDirections()
{
    // SDL_Log("Recalculating ray directions");
    m_RayDirections.resize(m_ViewportWidth * m_ViewportHeight);

    for (uint32_t y = 0; y < m_ViewportHeight; y++)
    {
        for (uint32_t x = 0; x < m_ViewportWidth; x++)
        {
            glm::vec2 coord = {(float)x / (float)m_ViewportWidth, (float)y / (float)m_ViewportHeight};
            coord = coord * 2.0f - 1.0f;

            glm::vec4 target = m_InverseProjection * glm::vec4(coord.x, coord.y, 1, 1);
            glm::vec3 rayDirection = glm::vec3(m_InverseView * glm::vec4(glm::normalize(glm::vec3(target) / target.w), 0));
            m_RayDirections[x + y * m_ViewportWidth] = rayDirection;
        }
    }
}
void Camera::RecalculateView()
{
    m_View = glm::lookAt(m_Position, m_Position + m_ForwardDirection, glm::vec3(0, 1, 0));
    m_InverseView = glm::inverse(m_View);
}
bool Camera::OnUpdate(float ts, SDL_Event e)
{
    float mouseX, mouseY;
    SDL_MouseButtonFlags flags = SDL_GetMouseState(&mouseX, &mouseY);
    mouseButtonDown = flags&SDL_BUTTON_RMASK;
    glm::vec2 currentMousePosition = glm::vec2{mouseX, mouseY};
    glm::vec2 delta = (currentMousePosition - m_LastMousePosition);
    const bool *keyboardState = SDL_GetKeyboardState(NULL);
    forwardDown = keyboardState[SDL_SCANCODE_W];
    backwardDown = keyboardState[SDL_SCANCODE_S];
    leftDown = keyboardState[SDL_SCANCODE_A];
    rightDown = keyboardState[SDL_SCANCODE_D];
    downDown = keyboardState[SDL_SCANCODE_Q];
    upDown = keyboardState[SDL_SCANCODE_E];


    if (e.button.type == SDL_EVENT_MOUSE_BUTTON_DOWN)
    {
        if (e.button.button == SDL_BUTTON_RIGHT)
        {
            // SDL_Log("Just clicked, resetting");
            delta = glm::vec2{0, 0};
        }
    }
    if (e.button.type == SDL_EVENT_MOUSE_BUTTON_UP)
    {
        if (e.button.button == SDL_BUTTON_RIGHT)
        {
            // SDL_Log("Just unclicked, resetting");
            delta = glm::vec2{0, 0};
            
        }
    }
    
    if (mouseButtonDown)
    {
        // SDL_Log("Mouse button down");
        SDL_CaptureMouse(true);
        m_LastMousePosition = glm::vec2{mouseX, mouseY};
        constexpr glm::vec3 upDirection(0.0f, 1.0f, 0.0f);
        glm::vec3 right = glm::cross(m_ForwardDirection, upDirection);
        float speed = 5.0f;
        bool moved = false;

        if (mouseButtonDown)
        {

            if (delta.x != 0.0f || delta.y != 0.0f)
            {
                // SDL_Log("Rotating");

                float pitchDelta = delta.y * GetRotationSpeed();
                float yawDelta = delta.x * GetRotationSpeed();

                glm::quat q = glm::normalize(glm::cross(glm::angleAxis(-pitchDelta, right),
                                                        glm::angleAxis(-yawDelta, glm::vec3(0.f, 1.0f, 0.0f))));
                m_ForwardDirection = glm::rotate(q, m_ForwardDirection);

                moved = true;
            }
        }

        if (forwardDown)
        {

            m_Position += m_ForwardDirection * speed * ts;
            moved = true;
        }
        if (backwardDown)
        {
            m_Position -= m_ForwardDirection * speed * ts;
            moved = true;
        }
        if (leftDown)
        {
            m_Position -= right * speed * ts;
            moved = true;
        }
        if (rightDown)
        {
            m_Position += right * speed * ts;
            moved = true;
        }
        if (downDown)
        {
            m_Position -= upDirection * speed * ts;
            moved = true;
        }
        if (upDown)
        {
            m_Position += upDirection * speed * ts;
            moved = true;
        }
        if (moved)
        {
            RecalculateView();
            RecalculateRayDirections();
        }
        CameraMovedLastFrame = moved;
    }
    else
    {
        // SDL_Log("Mouse button free");
        backwardDown = false;
        forwardDown = false;
        SDL_CaptureMouse(false);
    }
    return true;
}