#pragma once
#include "Mesh.h"
#include "Shader.h"
#include "Texture.h"
#include "Transform.h"
#include "Path.h"
#include "Helpers.h"

class Car
{
public:
    Car(const std::string& objfile, const std::string& path, float speed = 10.0f);
    Car(Car&& other);   //move constructor
    ~Car();
    float GetCarAngle();

    void Update(float elapsed);
    void Render(Shader* pshader, bool bShadowMap);
private:
    MultiMesh* m_CarMesh;
    Transform m_CarTransform;
    Path* m_CarPath;

    float m_fCarDefaultAngle;
    glm::vec3 m_CarDefaultFront;
    float m_carangle;
};

