#pragma once
#include <GL/glew.h>
#include <string>
#include "Transform.h"

class Shader
{
public:
	Shader(const std::string& fileNameVS, const std::string& fileNameFS);
	virtual ~Shader();

	void Bind();
	void SetUniform3f(const std::string& uname, const glm::vec3& val, bool optional = false);
	void SetUniform1f(const std::string& uname, const float& val, bool optional = false);
	void SetUniformMatrix4fv(const std::string& uname, const glm::mat4& val, bool optional = false);
	void SetUniformMatrix4fvArray(const std::string& uname, const glm::mat4* val, int count = 1, bool optional = false);
	void SetUniform1i(const std::string& uname, const int val, bool optional = false);
	void SetUniform1iArray(const std::string& uname, const int* val, int count = 1, bool optional = false);
protected:
	static const unsigned int NUM_SHADER = 2;
	GLuint m_program;
	GLuint m_shaders[NUM_SHADER];
};

void CheckShaderError(GLuint shader, GLuint flag, bool isProgram, const std::string& errorMsg);
std::string LoadShader(const std::string& fileName);
GLuint CreateShader(const std::string& code, GLuint type);

