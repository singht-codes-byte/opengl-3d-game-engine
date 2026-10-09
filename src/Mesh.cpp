#include "Mesh.h"
#include "obj_loader.h"
#include <vector>

Mesh::Mesh()
{
	m_pTexture = nullptr;
}

Mesh::Mesh(Vertex* vertices, unsigned int numVertices, unsigned int* indices, unsigned int numIndices)
{
	IndexedModel model;

	for (unsigned int i = 0; i < numVertices; i++)
	{
		model.positions.push_back(*(vertices[i].GetPos()));
		model.texCoords.push_back(*(vertices[i].GetTexCoord()));
		model.normals.push_back(*(vertices[i].GetNormal()));
	}

	for (unsigned int i = 0; i < numIndices; i++)
	{
		model.indices.push_back(indices[i]);
	}

	InitMesh(model);
}

void Mesh::InitMesh(const IndexedModel& model)
{
	m_drawCount = model.indices.size();
	if (m_drawCount == 0)
		return;

	glGenVertexArrays(1, &m_vertexArrayObject);
	glBindVertexArray(m_vertexArrayObject);
	{
		glGenBuffers(NUM_BUFFERS, m_vertexArrayBuffers);
		//position buffer
		glBindBuffer(GL_ARRAY_BUFFER, m_vertexArrayBuffers[POSITION_VB]);
		glBufferData(GL_ARRAY_BUFFER, model.positions.size() * sizeof(model.positions[0]), &model.positions[0], GL_STATIC_DRAW);
		//setup attribute vec3 position;
		glEnableVertexAttribArray(0);
		glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, 0);//attrib, num elements, type, TRUE to normalize, stride offset, first pointer offset

		//texCoord buffer
		glBindBuffer(GL_ARRAY_BUFFER, m_vertexArrayBuffers[TEXCOORD_VB]);
		glBufferData(GL_ARRAY_BUFFER, model.texCoords.size() * sizeof(model.texCoords[0]), &model.texCoords[0], GL_STATIC_DRAW);
		//setup attribute vec2 texCoord;
		glEnableVertexAttribArray(1);
		glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 0, 0);

		//normal buffer
		glBindBuffer(GL_ARRAY_BUFFER, m_vertexArrayBuffers[NORMAL_VB]);
		glBufferData(GL_ARRAY_BUFFER, model.normals.size() * sizeof(model.normals[0]), &model.normals[0], GL_STATIC_DRAW);
		//setup attribute vec3 normal;
		glEnableVertexAttribArray(2);
		glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, 0, 0);

		//element buffer
		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_vertexArrayBuffers[INDEX_VB]);
		glBufferData(GL_ELEMENT_ARRAY_BUFFER, model.indices.size() * sizeof(model.indices[0]), &model.indices[0], GL_STATIC_DRAW);
	}
	glBindVertexArray(0);	//unbind array

	m_pTexture = nullptr;
	if (model.matinfo.sKdTexFile != "")
	{
		m_pTexture = new Texture(model.matinfo.sKdTexFile);
	}
	m_ambient = model.matinfo.ambient;
	m_diffuse = model.matinfo.diffuse;
	m_specular = model.matinfo.specular;
	m_shininess = model.matinfo.shininess;
}

Mesh::~Mesh()
{
	//TODO: might need to delete the buffers
	glDeleteVertexArrays(1, &m_vertexArrayObject);
	if (m_pTexture)
		delete m_pTexture;
}

void Mesh::Draw(Shader* shader)
{
	if (m_drawCount == 0)
		return;

	if (m_pTexture)
	{
		//set texture id
		unsigned diff_tex_unit = 0;
		m_pTexture->Bind(diff_tex_unit);
		shader->SetUniform1i("material.diffuseTex", diff_tex_unit, true);
		shader->SetUniform1i("material.hasDiffuseTex", 1, true);
		//TODO: currently one mesh can only have one texture
		shader->SetUniform1i("material.hasSpecularTex", 0, true);
	}

	shader->SetUniform1i("material.refl_en", 0, true);
	if (2016 == m_drawCount) //TODO: worst way of identifying a mesh, currently this is for car body
		shader->SetUniform1i("material.refl_en", 1, true);

	//set material color
	shader->SetUniform1f("material.shininess", m_shininess, true);
	shader->SetUniform3f("material.ambient", m_ambient, true);
	shader->SetUniform3f("material.diffuse", m_diffuse, true);
	shader->SetUniform3f("material.specular", m_specular, true);

	glBindVertexArray(m_vertexArrayObject);
	{
		//glDrawArrays(GL_TRIANGLES, 0, m_drawCount);
		glDrawElements(GL_TRIANGLES, m_drawCount, GL_UNSIGNED_INT, 0);
	}
	glBindVertexArray(0);
}
