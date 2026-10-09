#include "Shader.h"
#include <iostream>
#include <fstream>
#include <glm/gtc/type_ptr.hpp>
#include <assert.h>

Shader::Shader(const std::string& fileNameVS, const std::string& fileNameFS)
{
	m_program = glCreateProgram();
	m_shaders[0] = CreateShader(LoadShader(fileNameVS), GL_VERTEX_SHADER);
	m_shaders[1] = CreateShader(LoadShader(fileNameFS), GL_FRAGMENT_SHADER);

	for (unsigned int i = 0; i < NUM_SHADER; i++)
		glAttachShader(m_program, m_shaders[i]);

	glLinkProgram(m_program);
	CheckShaderError(m_program, GL_LINK_STATUS, true, "Error:Linking Program");

	//when sampler2D and samperCube are mixed in same shader then validation fails
	if (fileNameFS != "fshader1.txt")
	{
		glValidateProgram(m_program);
		CheckShaderError(m_program, GL_VALIDATE_STATUS, true, "Error:Validating Program");
	}
}

Shader::~Shader()
{
	for (unsigned int i = 0; i < NUM_SHADER; i++)
	{
		glDetachShader(m_program, m_shaders[i]);
		glDeleteShader(m_shaders[i]);
	}
	glDeleteProgram(m_program);
}

void Shader::Bind()
{
	glUseProgram(m_program);
}


void Shader::SetUniform3f(const std::string& uname, const glm::vec3& val, bool optional)
{
	GLint uid = glGetUniformLocation(m_program, uname.c_str());
	if (uid == -1)
	{
		if (optional)
			return;
		assert(false);
	}
	glUniform3f(uid, val.x, val.y, val.z);
}

void Shader::SetUniform1f(const std::string& uname, const float& val, bool optional)
{
	GLint uid = glGetUniformLocation(m_program, uname.c_str());
	if (uid == -1)
	{
		if (optional)
			return;
		assert(false);
	}
	glUniform1f(uid, val);
}

void Shader::SetUniformMatrix4fv(const std::string& uname, const glm::mat4& val, bool optional)
{
	GLint uid = glGetUniformLocation(m_program, uname.c_str());
	if (uid == -1)
	{
		if (optional)
			return;
		assert(false);
	}
	glUniformMatrix4fv(uid, 1, GL_FALSE, glm::value_ptr(val));
}

void Shader::SetUniformMatrix4fvArray(const std::string& uname, const glm::mat4* val, int count, bool optional)
{
	GLint uid = glGetUniformLocation(m_program, uname.c_str());
	if (uid == -1)
	{
		if (optional)
			return;
		assert(false);
	}
	glUniformMatrix4fv(uid, count, GL_FALSE, glm::value_ptr(val[0]));
}

void Shader::SetUniform1i(const std::string& uname, const int val, bool optional)
{
	GLint uid = glGetUniformLocation(m_program, uname.c_str());
	if (uid == -1)
	{
		if (optional)
			return;
		assert(false);
	}
	glUniform1i(uid, val);
}

void Shader::SetUniform1iArray(const std::string& uname, const int* val, int count, bool optional)
{
	GLint uid = glGetUniformLocation(m_program, uname.c_str());
	if (uid == -1)
	{
		if (optional)
			return;
		assert(false);
	}
	glUniform1iv(uid, count, val);
}

GLuint CreateShader(const std::string& code, GLuint type)
{
	GLuint shader;

	shader = glCreateShader(type);
	//TODO: shader can be zero

	const GLchar* c_sourceCodes[1];
	GLint c_sourceCodeLengths[1];

	c_sourceCodes[0] = code.c_str();
	c_sourceCodeLengths[0] = code.length();

	glShaderSource(shader, 1, c_sourceCodes, c_sourceCodeLengths);
	glCompileShader(shader);

	CheckShaderError(shader, GL_COMPILE_STATUS, false, "Error:Compiling Program");

	return shader;
}

void CheckShaderError(GLuint shader, GLuint flag, bool isProgram, const std::string& errorMsg)
{
	GLint success = 0;
	GLchar error[1024] = { 0 };

	if (isProgram)
		glGetProgramiv(shader, flag, &success);
	else
		glGetShaderiv(shader, flag, &success);

	if (success == GL_FALSE)
	{
		if (isProgram)
			glGetProgramInfoLog(shader, sizeof(error), NULL, error);
		else
			glGetShaderInfoLog(shader, sizeof(error), NULL, error);

		std::cerr << errorMsg << ": '" << error << "'" << std::endl;
	}
}

std::string LoadShader(const std::string& fileName)
{
	std::ifstream file;
	file.open(fileName.c_str());

	std::string line;
	std::string output;

	if (file.is_open())
	{
		while (file.good())
		{
			getline(file, line);
			output.append(line);
			output.append("\n");
		}
	}
	else
	{
		std::cerr << "LoadShader failed: " << fileName << std::endl;
	}

	return output;
}
