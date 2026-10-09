#include"Scene2d.h"
#include <glm/gtc/matrix_transform.hpp>
#include "Helpers.h"

Scene2d::Scene2d(glm::vec2 topleft, float width, float height, const std::string& vshader, const std::string& fshader)
{
	//make a quad at top right with screen coordinate,
	//we will be using ortho projection with screen width, height, so it will work
	Vertex vertices[] = {
		Vertex(glm::vec3(topleft.x,              topleft.y,           0.0f), glm::vec2(0.0f, 1.0f)),	//top left
		Vertex(glm::vec3(topleft.x + width,      topleft.y,           0.0f), glm::vec2(1.0f, 1.0f)),	//top right
		Vertex(glm::vec3(topleft.x + width,      topleft.y - height,  0.0f), glm::vec2(1.0f, 0.0f)),	//bottom right
		Vertex(glm::vec3(topleft.x,              topleft.y - height,  0.0f), glm::vec2(0.0f, 0.0f))		//bottom left
	};

	unsigned int indices[] = { 0,1,2,  0,2,3 };

	m_box = new Mesh(vertices, sizeof(vertices) / sizeof(vertices[0]), indices, sizeof(indices) / sizeof(indices[0]));

	//initialize shader
	m_shader = new Shader(vshader, fshader);

	//setup projection
	//For rendering text we (usually) do not need perspective and 
	//using an orthographic projection matrix also allows us to specify all vertex coordinates in screen coordinates
	glm::mat4 projection = glm::ortho(0.0f, SCREEN_WIDTH_F, 0.0f, SCREEN_HEIGHT_F);
	m_shader->Bind();
	m_shader->SetUniformMatrix4fv("projection", projection);
}

Scene2d::~Scene2d()
{
	delete m_box;
	delete m_shader;
}

void Scene2d::Render()
{
	glDisable(GL_CULL_FACE);
	m_shader->Bind();
	m_box->Draw(m_shader);
	glEnable(GL_CULL_FACE);
}
