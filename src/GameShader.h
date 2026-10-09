#pragma once

#include "Shader.h"
#include "Camera.h"

class GameShader : public Shader
{
public:
	GameShader(const std::string& fileNameVS, const std::string& fileNameFS);
	virtual ~GameShader();

	void Update(const Camera& cam);

private:
	enum
	{
		PROJECTION_U,
		VIEW_U,
		MODEL_U,

		NUM_UNIFORMS
	};
	GLuint m_uniforms[NUM_UNIFORMS];
};