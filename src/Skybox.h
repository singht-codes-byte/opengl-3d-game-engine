#pragma once
#include <string>
#include <GL/glew.h>

#include "GameShader.h"
#include "Camera.h"

class Skybox
{
public:
	Skybox(const std::string& vshader, const std::string& fshader, const std::string& name);
	~Skybox();
	void Draw(Camera* cam);
	void BindCubeMap(unsigned int texture_unit);
protected:
	void loadCubeMapTexture(const std::string& name);
private:
	GameShader* m_shader;
	GLuint VAO;
	GLuint VBO;
	unsigned int m_texture;
};