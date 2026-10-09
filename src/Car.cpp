#include "Car.h"

Car::Car(const std::string& objfile, const std::string& path, float speed)
{
    m_CarMesh = new MultiMesh(objfile);
#ifdef DEBUG_SHADOW
    m_CarTransform.SetPos(glm::vec3(0.0f, 5.0f, 0.0f));
#else
    m_CarTransform.SetScale(glm::vec3(0.1f, 0.1f, 0.1f));
#endif
    m_CarPath = new Path(path, speed);
    m_fCarDefaultAngle = 90.0f;
    m_CarDefaultFront = glm::vec3(0.0f, 0.0f, 1.0f);
}

Car::Car(Car&& other)
{
    m_CarMesh = other.m_CarMesh;
    other.m_CarMesh = nullptr;

    m_CarTransform = other.m_CarTransform;

    m_CarPath = other.m_CarPath;
    other.m_CarPath = nullptr;

    m_fCarDefaultAngle = other.m_fCarDefaultAngle;
    m_CarDefaultFront = other.m_CarDefaultFront;
}

Car::~Car()
{
    delete m_CarPath;
    delete m_CarMesh;
}

float Car::GetCarAngle()
{
    return glm::degrees(m_carangle);
}

void Car::Update(float elapsed)
{
    glm::vec3 newpos;
    glm::vec3 newdir;

    //update path and get new position
    m_CarPath->Update(elapsed);
    m_CarPath->GetPosition(newpos, newdir);

    //calculate car angle while it is moving along the path
    m_carangle = MathUtil::AngleBetweenVectors(newdir, m_CarDefaultFront, glm::vec3(0.0f, 1.0f, 0.0f)) + glm::radians(m_fCarDefaultAngle);

    //set new position and angle
    m_CarTransform.SetPos(newpos + glm::vec3(0.0f, 0.2f, 0.0f));
    m_CarTransform.SetRot(glm::vec3(0.0f, m_carangle, 0.0f));
}

void Car::Render(Shader* pshader, bool bShadowMap)
{
    pshader->SetUniformMatrix4fv("model", m_CarTransform.GetModel());
    m_CarMesh->Draw(pshader);
}

