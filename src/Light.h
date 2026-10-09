#pragma once
#include "Shader.h"
#include "Transform.h"
#include "Helpers.h"
#include "Cube.h"
#include "Camera.h"
#include <memory>

class Light
{
public:
    Light(const std::string& name, glm::vec3 p) : m_name(name), m_lightpos(p) {
        m_pcube = std::make_unique<Cube>("basicvshader.txt", "basicfshader.txt");
    }
    virtual ~Light() {}
    virtual void LoadLight(Shader* pshader) = 0;
    glm::vec3 getPosition() {
        return m_lightpos;
    }
    glm::vec3 getColor() {
        return m_diffuse;
    }
    void setComponents(glm::vec3 a, glm::vec3 d, glm::vec3 s) {
        m_ambient = a; m_diffuse = d; m_specular = s;
    }
    void DrawCube(Camera* cam) {
        Transform lighttransform(m_lightpos, glm::vec3(), glm::vec3(0.2f, 0.5f, 0.2f)); //scale it oddly
        m_pcube->Draw(cam, glm::vec4(getColor(), 1.0f), lighttransform);
    }
protected:
    glm::vec3 m_lightpos;

    glm::vec3 m_ambient;
    glm::vec3 m_diffuse;
    glm::vec3 m_specular;

    std::string m_name;
    std::unique_ptr<Cube> m_pcube;
};

class DirectionalLight : public Light
{
public:
    DirectionalLight(const std::string& name, glm::vec3 p) : Light(name, p) {}
    ~DirectionalLight() {}
    virtual void LoadLight(Shader* pshader) override {
        pshader->SetUniform3f(m_name + ".direction", m_lightpos);
        pshader->SetUniform3f(m_name + ".ambient", m_ambient);
        pshader->SetUniform3f(m_name + ".diffuse", m_diffuse);
        pshader->SetUniform3f(m_name + ".specular", m_specular);
    }
};

class PointLight : public Light
{
public:
    PointLight(const std::string& name, glm::vec3 p) : Light(name, p) {
        m_constant = 1.0f;
        m_linear = 0.0f;
        m_quadratic = 0.0f;
    }
    PointLight(const std::string& name, glm::vec3 p, float constant, float linear, float quadratic) : Light(name, p) {
        m_constant = constant;
        m_linear = linear;
        m_quadratic = quadratic;
    }
    ~PointLight() {}
    virtual void LoadLight(Shader* pshader) override {
        pshader->SetUniform3f(m_name + ".position", m_lightpos);
        pshader->SetUniform3f(m_name + ".ambient", m_ambient);
        pshader->SetUniform3f(m_name + ".diffuse", m_diffuse);
        pshader->SetUniform3f(m_name + ".specular", m_specular);

        pshader->SetUniform1f(m_name + ".constant", m_constant);
        pshader->SetUniform1f(m_name + ".linear", m_linear);
        pshader->SetUniform1f(m_name + ".quadratic", m_quadratic);
    }
protected:
    float m_constant;
    float m_linear;
    float m_quadratic;
};
