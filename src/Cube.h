#pragma once
#include <string>
#include <GL/glew.h>

#include "GameShader.h"
#include "Camera.h"
#include "Texture.h"

class Cube
{
public:
	Cube(const std::string& vshader, const std::string& fshader);
	~Cube();
	void Draw(Camera* cam, const std::vector<glm::vec3>& vertices, glm::vec4 color, Transform trans = Transform());
	void Draw(Camera* cam, glm::vec4 color, Transform trans = Transform());
private:
	GameShader* m_shader;
	GLuint VAO;
	GLuint VBO[2];
};