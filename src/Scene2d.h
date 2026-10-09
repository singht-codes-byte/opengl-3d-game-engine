#pragma once
#include "Mesh.h"
#include "Shader.h"
#include "Texture.h"
#include "Transform.h"
#include <string>

class Scene2d
{
public:
	Scene2d(glm::vec2 topleft, float width, float height, const std::string& vshader, const std::string& fshader);
	~Scene2d();
	void Render();

private:
	Mesh* m_box;
	
	Transform m_transform;

	Shader* m_shader;
};