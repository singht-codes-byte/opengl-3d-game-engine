#include "Scene.h"

Scene::Scene()
{
    m_TerrainMesh = new MultiMesh("track.obj");

    m_TestMesh = new MultiMesh("texcube.obj");
    m_TestTransform.SetPos(glm::vec3(0.0f, 1.0f, 0.0f));

    m_vCars.push_back(Car("car1.obj", "Path_1.obj", 10.0f));
#ifndef DEBUG_SHADOW
    m_vCars.push_back(Car("car1.obj", "Path_2.obj", 12.0f));
    m_vCars.push_back(Car("car1.obj", "Path_3.obj", 8.0f));
    m_vCars.push_back(Car("car1.obj", "Path_4.obj", 14.0f));
#endif

    m_shader = nullptr;
}

Scene::~Scene()
{
    delete m_TerrainMesh;
    delete m_TestMesh;
}

void Scene::SetShader(Shader* pshader)
{
    m_shader = pshader;
    m_shader->Bind();
}

void Scene::Update(float elapsed)
{
    for (auto it = m_vCars.begin(); it != m_vCars.end(); it++)
        it->Update(elapsed);
}

void Scene::Render(bool bShadowMap)
{
    //draw terrain
    m_shader->SetUniformMatrix4fv("model", m_terraintransform.GetModel());
    m_TerrainMesh->Draw(m_shader);

    //draw car
    glDisable(GL_CULL_FACE);
    for (auto it = m_vCars.begin(); it != m_vCars.end(); it++)
    {
        it->Render(m_shader, bShadowMap);
    }
    glEnable(GL_CULL_FACE);

    //draw test
    m_shader->SetUniformMatrix4fv("model", m_TestTransform.GetModel());
    m_TestMesh->Draw(m_shader);
}
