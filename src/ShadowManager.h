#pragma once
#include <GL/glew.h>
#include <string>
#include "Shader.h"
#include "Camera.h"
#include "Scene.h"

class ShadowManager
{
public: //functions
    ShadowManager(const std::string& vshader, const std::string& fshader, glm::vec3 lightpos);
    ~ShadowManager();

    void RenderScene(Camera* cam, Scene* mainscene);

    void SetMainShaderParams(Shader* main_shader, unsigned int first_shadow_texture_unit);

    void BindDepthMap(unsigned int unit);

    void SetupLightMatrix(Camera* cam, unsigned int cascade_index);
    void Bind(unsigned int cascade_index);
    void Unbind();
    void BindDepthMapAll(unsigned int unit);

    Shader* GetShader();
    const glm::mat4* GetLightMatrix();

    std::vector<glm::vec3> GetFrustumCoordCameraSpace();
    std::vector<glm::vec3> GetFrustumCoordLightSpace();
    std::vector<glm::vec3> GetShadowOrthoBox();

protected: //functions
    void SetupTexture();
    void SetupFramebuffer();

    void CalculateCameraFrustum(Camera* cam, unsigned int cascade_index, std::vector<glm::vec3>& frustumCoordinates, glm::vec3& center, float& dist);

    void GetCubeMinMax(const std::vector<glm::vec3>& vCoord, float& left, float& right, float& bottom, float& top, float& near, float& far);
    std::vector<glm::vec3> GetCubeVertices(float left, float right, float bottom, float top, float near, float far);

    void ApplyMatrix(std::vector<glm::vec3>& vCoord, const glm::mat4& matrix);

protected: //members
    static const unsigned int SHADOW_SPLITS = 3;

private: //members
    GLuint m_depthMapFBO;
    GLuint m_depthMapTex[SHADOW_SPLITS];
    Shader* m_shader;

    const unsigned int SHADOW_MAP_SIZE = 3072;

    glm::vec3 m_lightPos;
    glm::vec3 m_adjustedlightpos;
    glm::mat4 m_lightSpaceMatrix[SHADOW_SPLITS];

    std::vector<glm::vec3> m_vFrustumCoordCS;
    std::vector<glm::vec3> m_vFrustumCoordLS;
    std::vector<glm::vec3> m_vShadowOrthoBox;
};