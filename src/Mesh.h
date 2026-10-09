#pragma once
#include <glm/glm.hpp>
#include <GL/glew.h>
#include "obj_loader.h"
#include "Texture.h"
#include "Shader.h"

class Vertex
{
public:
    Vertex(glm::vec3& pos, glm::vec2& texcoord, glm::vec3& normal = glm::vec3(0.0f, 0.0f, 0.0f))
        : m_pos(pos), m_texCoord(texcoord), m_normal(normal)
    {}
    inline glm::vec3* GetPos() { return &m_pos; }
    inline glm::vec2* GetTexCoord() { return &m_texCoord; }
    inline glm::vec3* GetNormal() { return &m_normal; }
private:
    glm::vec3 m_pos;
    glm::vec2 m_texCoord;
    glm::vec3 m_normal;
};

class Mesh
{
public:
    Mesh();
    Mesh(Vertex* vertices, unsigned int numVertices, unsigned int* indices, unsigned int numIndices);
    void InitMesh(const IndexedModel& model);
    virtual ~Mesh();

    void Draw(Shader* shader);
private:

    enum
    {
        POSITION_VB,
        TEXCOORD_VB,
        NORMAL_VB,
        INDEX_VB,

        NUM_BUFFERS
    };
    GLuint m_vertexArrayObject;
    GLuint m_vertexArrayBuffers[NUM_BUFFERS];
    unsigned int m_drawCount;

    //material info
    Texture* m_pTexture;
    glm::vec3 m_ambient;
    glm::vec3 m_diffuse;
    glm::vec3 m_specular;
    float m_shininess;
};

class MultiMesh
{
public:
    MultiMesh(const std::string& objfile)
    {
        OBJFile objloader(objfile);
        for (auto it = objloader.objModelList.begin(); it != objloader.objModelList.end(); it++)
        {
            Mesh* newmesh = new Mesh();
            newmesh->InitMesh((*it)->ToIndexedModel());
            meshlist.push_back(newmesh);
        }
    }
    ~MultiMesh()
    {
        for (auto it = meshlist.begin(); it != meshlist.end(); it++)
            delete* it;
    }
    void Draw(Shader* shader)
    {
        for (auto it = meshlist.begin(); it != meshlist.end(); it++)
            (*it)->Draw(shader);
    }
    void Draw(Shader* shader, int id)
    {
        meshlist[id]->Draw(shader);
    }
private:
    std::vector<Mesh*> meshlist;
};