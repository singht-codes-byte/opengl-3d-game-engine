#include "Cube.h"
#include "Transform.h"

Cube::Cube(const std::string& vshader, const std::string& fshader)
{
	//configure VAO and VBO for texture quads
	glGenVertexArrays(1, &VAO);
	glGenBuffers(2, VBO);

	glBindVertexArray(VAO);
	{
		glBindBuffer(GL_ARRAY_BUFFER, VBO[0]);
		{
			//The 3d cube requires 6x6 vertices of 3 floats each so we reserve 6x6 * 3 floats of memory.
			//Because we'll be updating the content of the VBO's memory quite often we'll allocate the memory with GL_DYNAMIC_DRAW. 
			glBufferData(GL_ARRAY_BUFFER, sizeof(GLfloat) * 6 * 6 * 3, NULL, GL_DYNAMIC_DRAW);

			//setup layout (location = 0) in vec4 vertex;
			glEnableVertexAttribArray(0);
			glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, 0);//attrib, num elements, type, TRUE to normalize, stride offset, first pointer offset
		}
		glBindBuffer(GL_ARRAY_BUFFER, 0);
	}
	glBindVertexArray(0);
	//initialize shader
	m_shader = new GameShader(vshader, fshader);
}

Cube::~Cube()
{
	glDeleteVertexArrays(1, &VAO);
	delete m_shader;
}

void Cube::Draw(Camera* cam, glm::vec4 color, Transform trans)
{
	std::vector<glm::vec3> cube;
	float left, right, top, bottom, near, far;
	//a unit cube
	left = bottom = far = -1.0f;
	right = top = near = 1.0f;

	//create box, front box
	cube.push_back(glm::vec3(left, top, near));	//topleft
	cube.push_back(glm::vec3(right, top, near));	//topright
	cube.push_back(glm::vec3(left, bottom, near));	//bottomleft
	cube.push_back(glm::vec3(right, bottom, near));	//bottomright

	//create box, back box
	cube.push_back(glm::vec3(left, top, far));	//topleft
	cube.push_back(glm::vec3(right, top, far));	//topright
	cube.push_back(glm::vec3(left, bottom, far));	//bottomleft
	cube.push_back(glm::vec3(right, bottom, far));	//bottomright

	Draw(cam, cube, color, trans);
}

void Cube::Draw(Camera* cam, const std::vector<glm::vec3>& vertices, glm::vec4 color, Transform trans)
{
	m_shader->Bind();
	m_shader->SetUniform3f("ccolor", glm::vec3(color));
	m_shader->SetUniform1f("alpha", color.w);
	m_shader->Update(*cam);
	m_shader->SetUniformMatrix4fv("model", trans.GetModel());

	glDisable(GL_CULL_FACE);
	//glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
	glm::vec3 vertices_set[6][6];
#define SET_FACE(face, tl, tr, bl, br)				\
		vertices_set[face][0] = vertices[tl];  \
		vertices_set[face][1] = vertices[tr];  \
		vertices_set[face][2] = vertices[br];  \
											   \
		vertices_set[face][3] = vertices[tl];  \
		vertices_set[face][4] = vertices[br];  \
		vertices_set[face][5] = vertices[bl];

	glBindVertexArray(VAO);
	{
		//face front
		SET_FACE(0, 0, 1, 2, 3);

		//face back
		SET_FACE(1, 4, 5, 6, 7);

		//face left
		SET_FACE(2, 0, 4, 2, 6);

		//face right
		SET_FACE(3, 1, 5, 3, 7);

		//face top
		SET_FACE(4, 0, 4, 1, 5);

		//face bottom
		SET_FACE(5, 2, 6, 3, 7);

		glBindBuffer(GL_ARRAY_BUFFER, VBO[0]);
		{
			glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertices_set), vertices_set);
		}
		glBindBuffer(GL_ARRAY_BUFFER, 0);

		glDrawArrays(GL_TRIANGLES, 0, 36);

	}
	glBindVertexArray(0);
	//glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
	glEnable(GL_CULL_FACE);
}