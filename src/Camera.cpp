#include "Camera.h"
#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/transform.hpp>
#include "Helpers.h"
#include <sstream>

Camera::Camera(const glm::vec3 pos, float fov, float aspect, float zNear, float zFar) :
    m_movespeed(0.2f),
    m_mousespeed(0.05f), m_fMouseYaw(0), m_fMousePitch(0),
    m_locked(false), m_lockedcount(0)
{
    // zNear: Near clipping plane. Keep as big as possible, or you'll get precision issues.
    // zFar:  Far clipping plane. Keep as little as possible.
    m_perspective = glm::perspective(fov, aspect, zNear, zFar);
    m_fov = fov;
    m_aspectRatio = aspect;
    m_zNear = zNear;
    m_zFar = zFar;
    m_position = pos;
    m_forward = glm::vec3(0, 0, -1.0f);
    m_up = glm::vec3(0, 1.0f, 0);

    m_testposition = m_position;
    m_testforward = m_forward;
    m_testup = m_up;
    m_btest = false;
    m_btoggleview = false;

    m_campath = new Path("Path_2.obj");
    //m_campath->SetDirectionFlag(false);
    //m_campath->SetSpeed(40.0f);
}

Camera::~Camera()
{

}

glm::mat4 Camera::GetView() const
{
    //view matrix created by lookAt
    if (m_btoggleview) {
        //setup camera from light's point of view
        return m_lightview;
    }
    else {
        glm::vec3 target = m_position + m_forward;
        return glm::lookAt(m_position, target, m_up);
    }
}

glm::mat4 Camera::GetProjection() const
{
    if (m_btoggleview) {
        return m_lightprojection;
    }
    else {
        //perspective is projection
        return m_perspective;
    }
}

glm::vec3 Camera::GetPos() const
{
    return m_position;
}

void Camera::GetCameraConfiguration(glm::vec3& position, glm::vec3& forward, glm::vec3& up, float& near, float& fov, float& aspect_ratio)
{
#ifdef DEBUG_SHADOW
    position = m_testposition;
    forward = m_testforward;
    up = m_testup;
#else
    position = m_position;
    forward = m_forward;
    up = m_up;
#endif
    near = m_zNear;
    fov = m_fov;
    aspect_ratio = m_aspectRatio;
}

//q1(0)   sin=0  cos=1
//q2(90)  sin=1  cos=0
//q3(180) sin=0  cos=-1
//q4(270) sin=-1 cos=0
void Camera::OnLeftKey()
{
    glm::vec3 newpos = (m_btest) ? m_testposition : m_position;
    glm::vec3 newforward = (m_btest) ? m_testforward : m_forward;

    if (m_locked)
    {
        newpos = glm::rotate(GetLockedAngle(), m_up) * glm::vec4(newpos, 1.0f);
        newforward = glm::rotate(GetLockedAngle(), m_up) * glm::vec4(newforward, 1.0f);
    }
    else
    {
        newpos -= glm::normalize(glm::cross(newforward, m_up)) * m_movespeed;
    }

    if (m_btest)
    {
        m_testposition = newpos;
        m_testforward = newforward;
    }
    else
    {
        m_position = newpos;
        m_forward = newforward;
    }
}

void Camera::OnRightKey()
{
    glm::vec3 newpos = (m_btest) ? m_testposition : m_position;
    glm::vec3 newforward = (m_btest) ? m_testforward : m_forward;

    if (m_locked)
    {
        newpos = glm::rotate(-GetLockedAngle(), m_up) * glm::vec4(newpos, 1.0f);
        newforward = glm::rotate(-GetLockedAngle(), m_up) * glm::vec4(newforward, 1.0f);
    }
    else
    {
        newpos += glm::normalize(glm::cross(newforward, m_up)) * m_movespeed;
    }
    if (m_btest)
    {
        m_testposition = newpos;
        m_testforward = newforward;
    }
    else
    {
        m_position = newpos;
        m_forward = newforward;
    }
}

float Camera::GetLockedAngle()
{
    return glm::radians(static_cast<float>(m_lockedcount));
}

void Camera::OnUpKey()
{
    glm::vec3 newpos = (m_btest) ? m_testposition : m_position;
    glm::vec3 newforward = (m_btest) ? m_testforward : m_forward;

    if (!m_locked)
        newpos += m_movespeed * newforward;
    if (m_btest)
    {
        m_testposition = newpos;
        m_testforward = newforward;
    }
    else
    {
        m_position = newpos;
        m_forward = newforward;
    }
}

void Camera::OnDownKey()
{
    glm::vec3 newpos = (m_btest) ? m_testposition : m_position;
    glm::vec3 newforward = (m_btest) ? m_testforward : m_forward;

    if (!m_locked)
        newpos -= m_movespeed * newforward;
    if (m_btest)
    {
        m_testposition = newpos;
        m_testforward = newforward;
    }
    else
    {
        m_position = newpos;
        m_forward = newforward;
    }
}

void Camera::MoveCamera(glm::vec3 fromPos, glm::vec3 toPos)
{
    m_position = fromPos;
    m_forward = fromPos - toPos;
}

void Camera::OnKeyPress(SDL_Keycode code)
{
    if (SDLK_l == code)	//l key for lock and rotate on y axis
    {
        m_locked = !m_locked;
        m_lockedcount = 2;
    }
#ifdef DEBUG_SHADOW
    if (SDLK_t == code)
    {
        m_btest = !m_btest;
    }
    if (SDLK_d == code)
    {
        m_btoggleview = !m_btoggleview;
    }
#endif
}

void Camera::OnMouseMove(int x, int y)
{
    if (m_locked)
        return;

    //mouse move is dependent on prev mouse coordinate for calc, which is wrong if front is changed by some other func
    //TODO: it should be able to use camera front to recalculate existing pitch and yaw, and contribute some factor to it
    m_fMouseYaw += ((x - m_nMouseLastX) * m_mousespeed);
    m_fMousePitch += ((m_nMouseLastY - y) * m_mousespeed);

    m_fMousePitch = (m_fMousePitch > 89.0f) ? 89.0f : m_fMousePitch;
    m_fMousePitch = (m_fMousePitch < -89.0f) ? -89.0f : m_fMousePitch;

    glm::vec3 front;
    front.z = cos(glm::radians(m_fMousePitch)) * cos(glm::radians(m_fMouseYaw));
    front.y = sin(glm::radians(m_fMousePitch));
    front.x = cos(glm::radians(m_fMousePitch)) * sin(glm::radians(m_fMouseYaw));

    m_forward = glm::normalize(front);

    m_nMouseLastX = x;
    m_nMouseLastY = y;
}

void Camera::OnMouseClick(bool bPressed, int x, int y)
{
    if (bPressed)
    {
        m_nMouseLastX = x;
        m_nMouseLastY = y;
    }
}

std::string Camera::ToString()
{
    std::ostringstream out;
    out << *this;
    return out.str();
}

std::ostream& operator<<(std::ostream& out, const Camera& cam)
{
    out << "Camera:Pos" << cam.m_position
        << " Front" << cam.m_forward;
    if (cam.m_locked)
    {
        out << " [Locked]";
    }
    if (cam.m_btest)
    {
        out << " [Test]";
    }
    if (cam.m_btoggleview)
    {
        out << " [LightView]";
    }
    return out;
}

void Camera::Update(float elapsed)
{
    glm::vec3 newpos;
    glm::vec3 newdir;

    m_campath->Update(elapsed);
    m_campath->GetPosition(newpos, newdir);

    float camdist = 1.25f;
    float camheight = 0.5f;
    float forwardYaxisOffset = -0.0f;
    //add a y axis off to the new position
#ifdef DEBUG_SHADOW
    m_testposition = newpos + glm::vec3(0.0f, camheight, 0.0f) + newdir * camdist;    //let's get little back in same direction
    m_testforward = -newdir + glm::vec3(0.0f, forwardYaxisOffset, 0.0f);    //its reverse of direction somehow :-)
#else
    m_position = newpos + glm::vec3(0.0f, camheight, 0.0f) + newdir * camdist;    //let's get little back in same direction
    m_forward = -newdir + glm::vec3(0.0f, forwardYaxisOffset, 0.0f);    //its reverse of direction somehow :-)
#endif
}
