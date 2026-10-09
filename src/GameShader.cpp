#include "GameShader.h"

GameShader::GameShader(const std::string& fileNameVS, const std::string& fileNameFS) :
	Shader(fileNameVS, fileNameFS)
{
	glBindAttribLocation(m_program, 0, "position");
	glBindAttribLocation(m_program, 1, "texCoord");
	glBindAttribLocation(m_program, 2, "normal");

	m_uniforms[PROJECTION_U] = glGetUniformLocation(m_program, "projection");
	m_uniforms[VIEW_U] = glGetUniformLocation(m_program, "view");
	m_uniforms[MODEL_U] = glGetUniformLocation(m_program, "model");
}

GameShader::~GameShader()
{

}

void GameShader::Update(const Camera& cam)
{
	glm::mat4 projection = cam.GetProjection();
	glm::mat4 view = cam.GetView();

	glUniformMatrix4fv(m_uniforms[PROJECTION_U], 1, GL_FALSE, &projection[0][0]);
	glUniformMatrix4fv(m_uniforms[VIEW_U], 1, GL_FALSE, &view[0][0]);
}
