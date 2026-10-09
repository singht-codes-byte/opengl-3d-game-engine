#pragma once

#include <glm/glm.hpp>
#include "IUserInterface.h"
#include <string>
#include <vector>
#include "Path.h"

//from the model view projection system
//this creates view and projecction matrix, collectively represented by camera
class Camera : public IKeyHandler, public IMouseHandler
{
public:
	Camera(const glm::vec3 pos, float fov, float aspect, float zNear, float zFar);
	~Camera();

	glm::mat4 GetView() const;
	glm::mat4 GetProjection() const;
	glm::vec3 GetPos() const;

	void MoveCamera(glm::vec3 fromPos, glm::vec3 toPos);

	void Update(float elapsed);

	void OnLeftKey() override;
	void OnRightKey() override;
	void OnUpKey() override;
	void OnDownKey() override;
	void OnKeyPress(SDL_Keycode code) override;

	void OnMouseMove(int x, int y) override;
	void OnMouseClick(bool bPressed, int x, int y) override;

	void SetLights(const glm::mat4& lightview, const glm::mat4& lightprojection) {
		m_lightview = lightview;
		m_lightprojection = lightprojection;
	};
	void GetCameraConfiguration(glm::vec3& position, glm::vec3& forward, glm::vec3& up, float& near, float& fov, float& aspect_ratio);

	std::string ToString();

	friend std::ostream& operator<<(std::ostream& out, const Camera& cam);

protected:
	float GetLockedAngle();

private:
	float m_fov;
	float m_aspectRatio;
	float m_zNear;
	float m_zFar;

	glm::mat4 m_perspective;	//persepective is holds he projection matrix, which is mostly same throughout
	glm::vec3 m_position;
	glm::vec3 m_forward;
	glm::vec3 m_up;

	glm::vec3 m_testposition;
	glm::vec3 m_testforward;
	glm::vec3 m_testup;

	glm::mat4 m_lightview;
	glm::mat4 m_lightprojection;

	bool m_btest;
	bool m_btoggleview;

	const float m_movespeed;

	const float m_mousespeed;
	int m_nMouseLastX;
	int m_nMouseLastY;
	float m_fMouseYaw;
	float m_fMousePitch;

	bool m_locked;
	unsigned int m_lockedcount;

	Path* m_campath;
};
