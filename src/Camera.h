#pragma once
#include <vector>
#include <glm/vec3.hpp>
#include <SDL3/SDL_events.h>
#include <glm/mat4x4.hpp>
class Camera{
public:
    glm::vec3 position;
    float fov;
    float nearClip;
    float farClip;
    bool CameraMovedLastFrame =false;
    Camera(
        float _fov,
    float _nearClip,
    float _farClip
    ):
        fov{_fov}, nearClip{_nearClip}, farClip{_farClip}
    {
        m_ForwardDirection = glm::vec3{0,0,-1};
        m_Position = glm::vec3{0,0,5.0f};
    };
    
    bool OnUpdate(float ts, SDL_Event e);
    void Resize(uint32_t width, uint32_t height);
    const glm::mat4& GetProjection() const { return m_Projection; }
	const glm::mat4& GetInverseProjection() const { return m_InverseProjection; }
	const glm::mat4& GetView() const { return m_View; }
	const glm::mat4& GetInverseView() const { return m_InverseView; }
	
	const glm::vec3& GetPosition() const { return m_Position; }
	const glm::vec3& GetDirection() const { return m_ForwardDirection; }
    const std::vector<glm::vec3>& GetRayDirections() const { return m_RayDirections; }
    
    bool mouseButtonDown = false;
    bool forwardDown = false;
    bool backwardDown = false;
    bool leftDown = false;
    bool rightDown = false;
    bool upDown = false;
    bool downDown = false;
    
    float GetRotationSpeed();
private:
	void RecalculateProjection();
	void RecalculateView();
	void RecalculateRayDirections();
private:
	glm::mat4 m_Projection{ 1.0f };
	glm::mat4 m_View{ 1.0f };
	glm::mat4 m_InverseProjection{ 1.0f };
	glm::mat4 m_InverseView{ 1.0f };

	float m_VerticalFOV = 45.0f;
	float m_NearClip = 0.1f;
	float m_FarClip = 100.0f;

	glm::vec3 m_Position{0.0f, 0.0f, -50.0f};
	glm::vec3 m_ForwardDirection{0.0f, 0.0f, 0.0f};

	// Cached ray directions
	std::vector<glm::vec3> m_RayDirections;

	glm::vec2 m_LastMousePosition{ 0.0f, 0.0f };

	uint32_t m_ViewportWidth = 0, m_ViewportHeight = 0;
};