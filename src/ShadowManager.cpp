#include "ShadowManager.h"
#include "Shader.h"
#include <glm/gtc/matrix_transform.hpp>
#include <algorithm>

ShadowManager::ShadowManager(const std::string& fileNameVS, const std::string& fileNameFS, glm::vec3 lightpos) :
    m_shader(nullptr)
{
    SetupTexture();
    SetupFramebuffer();

    //setup shader
    m_shader = new Shader(fileNameVS, fileNameFS);

    m_lightPos = lightpos;
}


void ShadowManager::SetupTexture()
{
    glGenTextures(SHADOW_SPLITS, m_depthMapTex);

    for (unsigned int i = 0; i < SHADOW_SPLITS; i++)
    {
        glBindTexture(GL_TEXTURE_2D, m_depthMapTex[i]);

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER/*GL_REPEAT*/);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER/*GL_REPEAT*/);

        glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
        glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

        //storing a border color and set the depth map’s
        //	texture wrap options to GL_CLAMP_TO_BORDER, to avoid permanent shadow outside frustum
        GLfloat borderColor[] = { 1.0,1.0,1.0,1.0 };
        glTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR, borderColor);

        //set depth component instead of rgba as in normal texture
        glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT16, SHADOW_MAP_SIZE, SHADOW_MAP_SIZE, 0, GL_DEPTH_COMPONENT, GL_FLOAT, nullptr);
    }
}

void ShadowManager::SetupFramebuffer()
{
    //setup framebuffer
    glGenFramebuffers(1, &m_depthMapFBO);
    glBindFramebuffer(GL_FRAMEBUFFER, m_depthMapFBO);
    {
        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, m_depthMapTex[0], 0);
        glDrawBuffer(GL_NONE);	//set read and draw to none, because we do not need color buffer
        glReadBuffer(GL_NONE);
    }
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

std::vector<glm::vec3> ShadowManager::GetFrustumCoordCameraSpace()
{
    return m_vFrustumCoordCS;
}


std::vector<glm::vec3> ShadowManager::GetFrustumCoordLightSpace()
{
    return m_vFrustumCoordLS;
}

std::vector<glm::vec3> ShadowManager::GetShadowOrthoBox()
{
    return m_vShadowOrthoBox;
}

void ShadowManager::SetupLightMatrix(Camera* cam, unsigned int cascade_index)
{
    std::vector<glm::vec3> vFrustumCoordCS;
    std::vector<glm::vec3> vFrustumCoordLS;
    std::vector<glm::vec3> vShadowOrthoBox;

    //get camera's near and far plane coordinates
    glm::vec3 lightTarget;
    float distCS;

    CalculateCameraFrustum(cam, cascade_index, vFrustumCoordCS, lightTarget, distCS);

    //place the light from frustum center to frustum distance in the light direction
    glm::vec3 lightDir = glm::normalize(m_lightPos)/* * (static_cast<float>(cascade_index) + 1.0f)*/;   //create position of light based on cascade index
    m_adjustedlightpos = (lightTarget + lightDir);

    //setup camera from light's point of view
    glm::mat4 lightView = glm::lookAt(m_adjustedlightpos,
        lightTarget,
        glm::vec3(0.0f, 1.0f, 0.0f));

    vFrustumCoordLS = vFrustumCoordCS;
    ApplyMatrix(vFrustumCoordLS, lightView);

    //find min max
    float left = 1000000.0f, right = -1000000.0f, bottom = 1000000.0f, top = -1000000.0f, zNear = 1000000.0f, zFar = -1000000.0f;
    GetCubeMinMax(vFrustumCoordLS, left, right, bottom, top, zNear, zFar);
    zFar = zFar - zNear;	//this helps in covering more depth or z axis from lightview

    //using an orthographic p2rojection matrix for light view
    glm::mat4 lightprojection = glm::ortho(left, right, bottom, top, zNear, zFar);
    m_lightSpaceMatrix[cascade_index] = lightprojection * lightView;
    m_shader->Bind();
    m_shader->SetUniformMatrix4fv("lightSpaceMatrix", m_lightSpaceMatrix[cascade_index]);

    vShadowOrthoBox = GetCubeVertices(left, right, bottom, top, zNear, zFar);
    ApplyMatrix(vShadowOrthoBox, glm::inverse(lightView));  //bring these coordinates to the world space by multiplying with inverse of view

    //for debug key (d), setup which cascaded view we want to see
    if (cascade_index == 0) {
        cam->SetLights(lightView, lightprojection);
        m_vFrustumCoordCS = vFrustumCoordCS;
        m_vFrustumCoordLS = vFrustumCoordLS;
        m_vShadowOrthoBox = vShadowOrthoBox;
    }
}

void ShadowManager::CalculateCameraFrustum(Camera* cam, unsigned int cascade_index, std::vector<glm::vec3>& frustumCoordinates, glm::vec3& center, float& dist)
{
    glm::vec3 cam_position;
    glm::vec3 cam_forward;
    glm::vec3 cam_up;
    float cam_near = 0.0f;
    float cam_fov = 0.0f;
    float cam_aspectratio = 0.0f;

    cam->GetCameraConfiguration(cam_position, cam_forward, cam_up, cam_near, cam_fov, cam_aspectratio);

    frustumCoordinates.clear();

    //split partitions, 
    //TODO: this should actually come from ShadowManager or may be whole of this function should be in ShadowManager
    float splits[SHADOW_SPLITS][2] = {
        { cam_near, 7.0f },
        { 7.0f, 15.0f },
        { 15.0f, 30.0f }
    };

    float neardistance = splits[cascade_index][0];
    float fardistance = splits[cascade_index][1];

    float tanfov = glm::tan(glm::radians(cam_fov / 2));
    glm::vec3 right = glm::normalize(glm::cross(cam_forward, cam_up));	//normalized right direction vector

                                                                //calculate height,width of near box
    float nearHeight = (neardistance * tanfov) * 2;
    float nearWidth = nearHeight * cam_aspectratio;
    //get their center points
    glm::vec3 centerNear = cam_position + cam_forward * neardistance;
    //generate their coordinates
    frustumCoordinates.push_back(glm::vec3(centerNear + cam_up * nearHeight / 2.0f - right * nearWidth / 2.0f));	//topleft
    frustumCoordinates.push_back(glm::vec3(centerNear + cam_up * nearHeight / 2.0f + right * nearWidth / 2.0f));	//topright
    frustumCoordinates.push_back(glm::vec3(centerNear - cam_up * nearHeight / 2.0f - right * nearWidth / 2.0f));	//bottomleft
    frustumCoordinates.push_back(glm::vec3(centerNear - cam_up * nearHeight / 2.0f + right * nearWidth / 2.0f));	//bottomright

                                                                                                            //calculate height,width of far box
    float farHeight = (fardistance * tanfov) * 2;
    float farWidth = farHeight * cam_aspectratio;
    //get their center points
    glm::vec3 centerFar = cam_position + cam_forward * fardistance;
    //generate their coordinates
    frustumCoordinates.push_back(glm::vec3(centerFar + cam_up * farHeight / 2.0f - right * farWidth / 2.0f));	//topleft
    frustumCoordinates.push_back(glm::vec3(centerFar + cam_up * farHeight / 2.0f + right * farWidth / 2.0f));	//topright
    frustumCoordinates.push_back(glm::vec3(centerFar - cam_up * farHeight / 2.0f - right * farWidth / 2.0f));	//bottomleft
    frustumCoordinates.push_back(glm::vec3(centerFar - cam_up * farHeight / 2.0f + right * farWidth / 2.0f));	//bottomright

    center = glm::vec3(0, 0, 0);
    float minz = 1000000.0f, maxz = -1000000.0f;
    //center is average of all corners
    for (auto itr = frustumCoordinates.begin(); itr != frustumCoordinates.end(); itr++)
    {
        center += *itr;
        minz = (minz < itr->z) ? minz : itr->z;
        maxz = (maxz > itr->z) ? maxz : itr->z;
    }
    center /= 8.0f;
    dist = maxz - minz;
}

void ShadowManager::GetCubeMinMax(const std::vector<glm::vec3>& vCoord, float& left, float& right, float& bottom, float& top, float& near, float& far)
{
    left = 1000000.0f, right = -1000000.0f, bottom = 1000000.0f, top = -1000000.0f, near = 1000000.0f, far = -1000000.0f;
    for (auto it = vCoord.begin(); it != vCoord.end(); it++)
    {
        left = (it->x < left) ? it->x : left;
        right = (it->x > right) ? it->x : right;
        bottom = (it->y < bottom) ? it->y : bottom;
        top = (it->y > top) ? it->y : top;
        near = (it->z < near) ? it->z : near;
        far = (it->z > far) ? it->z : far;
    }
}

std::vector<glm::vec3> ShadowManager::GetCubeVertices(float left, float right, float bottom, float top, float near, float far)
{
    std::vector<glm::vec3> cube;

    //create shadow box, front box
    cube.push_back(glm::vec3(left, top, near));	//topleft
    cube.push_back(glm::vec3(right, top, near));	//topright
    cube.push_back(glm::vec3(left, bottom, near));	//bottomleft
    cube.push_back(glm::vec3(right, bottom, near));	//bottomright

    //create shadow box, back box
    cube.push_back(glm::vec3(left, top, far));	//topleft
    cube.push_back(glm::vec3(right, top, far));	//topright
    cube.push_back(glm::vec3(left, bottom, far));	//bottomleft
    cube.push_back(glm::vec3(right, bottom, far));	//bottomright

    return cube;
}

void ShadowManager::ApplyMatrix(std::vector<glm::vec3>& vCoord, const glm::mat4& matrix)
{
    for (auto it = vCoord.begin(); it != vCoord.end(); it++)
        *it = matrix * glm::vec4(*it, 1.0f);
}

const glm::mat4* ShadowManager::GetLightMatrix()
{
    return m_lightSpaceMatrix;
}

void ShadowManager::SetMainShaderParams(Shader* main_shader, unsigned int first_shadow_texture_unit)
{
    main_shader->SetUniform1i("mapSize", SHADOW_MAP_SIZE);
    main_shader->SetUniform1i("num_shadow_splits", SHADOW_SPLITS);
    main_shader->SetUniformMatrix4fvArray("lightSpaceMatrix", GetLightMatrix(), SHADOW_SPLITS);

    int shadowmap_tex_id[SHADOW_SPLITS] = { first_shadow_texture_unit,first_shadow_texture_unit + 1,first_shadow_texture_unit + 2 };
    main_shader->SetUniform1iArray("shadowMap", shadowmap_tex_id, SHADOW_SPLITS);

    BindDepthMapAll(first_shadow_texture_unit);
}

void ShadowManager::RenderScene(Camera* cam, Scene* mainscene)
{
    for (unsigned int i = 0; i < SHADOW_SPLITS; i++)
    {
        Bind(i);
        SetupLightMatrix(cam, i);
        mainscene->SetShader(GetShader());
        mainscene->Render(true);
        Unbind();
    }
}

void ShadowManager::Bind(unsigned int cascade_index)
{
    glViewport(0, 0, SHADOW_MAP_SIZE, SHADOW_MAP_SIZE);
    glBindFramebuffer(GL_FRAMEBUFFER, m_depthMapFBO);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, m_depthMapTex[cascade_index], 0);
    glClear(GL_DEPTH_BUFFER_BIT);
}

void ShadowManager::BindDepthMapAll(unsigned int unit)
{
    assert(unit >= 0 && unit <= 31);

    glActiveTexture(GL_TEXTURE0 + unit);
    glBindTexture(GL_TEXTURE_2D, m_depthMapTex[0]);

    glActiveTexture(GL_TEXTURE0 + unit + 1);
    glBindTexture(GL_TEXTURE_2D, m_depthMapTex[1]);

    glActiveTexture(GL_TEXTURE0 + unit + 2);
    glBindTexture(GL_TEXTURE_2D, m_depthMapTex[2]);
}

void ShadowManager::BindDepthMap(unsigned int unit)
{
    assert(unit >= 0 && unit <= 31);

    glActiveTexture(GL_TEXTURE0 + 0);
    glBindTexture(GL_TEXTURE_2D, m_depthMapTex[unit]);
}

Shader* ShadowManager::GetShader()
{
    return m_shader;
}

void ShadowManager::Unbind()
{
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

ShadowManager::~ShadowManager()
{
    glDeleteTextures(SHADOW_SPLITS, m_depthMapTex);
    glDeleteFramebuffers(1, &m_depthMapFBO);

    if (m_shader)
        delete m_shader;
}

