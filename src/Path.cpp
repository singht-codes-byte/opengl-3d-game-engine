#include "Path.h"
#include "obj_loader.h"
#include <glm/glm.hpp>
#include "Helpers.h"
#include <iostream>

Path::Path(float speed, float initialIndex, bool loop)
{
    m_bForward = true;
    m_fIndex = 0.0f;
    m_fInitialIndex = initialIndex;
    m_bLoop = loop;
    m_fSpeed = speed;
    m_name = "default";

    glm::vec3 cam_path[] = {
        glm::vec3(-9.144917,0.000000,0.000000),
        glm::vec3(-9.061407,0.000000,-1.240605),
        glm::vec3(-8.818151,0.000000,-2.430575),
        glm::vec3(-8.426060,0.000000,-3.558999),
        glm::vec3(-7.896044,0.000000,-4.614966),
        glm::vec3(-7.239016,0.000000,-5.587565),
        glm::vec3(-6.465886,0.000000,-6.465885),
        glm::vec3(-5.587566,0.000000,-7.239015),
        glm::vec3(-4.614967,0.000000,-7.896043),
        glm::vec3(-3.558999,0.000000,-8.426059),
        glm::vec3(-2.430575,0.000000,-8.818150),
        glm::vec3(-1.240605,0.000000,-9.061406),
        glm::vec3(0.000000,0.000000,-9.144917),
        glm::vec3(1.240605,0.000000,-9.061407),
        glm::vec3(2.430575,0.000000,-8.818151),
        glm::vec3(3.558999,0.000000,-8.426060),
        glm::vec3(4.614966,0.000000,-7.896044),
        glm::vec3(5.587565,0.000000,-7.239016),
        glm::vec3(6.465885,0.000000,-6.465886),
        glm::vec3(7.239015,0.000000,-5.587566),
        glm::vec3(7.896043,0.000000,-4.614967),
        glm::vec3(8.426059,0.000000,-3.558999),
        glm::vec3(8.818150,0.000000,-2.430575),
        glm::vec3(9.061406,0.000000,-1.240605),
        glm::vec3(9.144917,0.000000,0.000000),
        glm::vec3(9.061407,0.000000,1.240605),
        glm::vec3(8.818151,0.000000,2.430575),
        glm::vec3(8.426060,0.000000,3.558999),
        glm::vec3(7.896044,0.000000,4.614966),
        glm::vec3(7.239016,0.000000,5.587565),
        glm::vec3(6.465886,0.000000,6.465885),
        glm::vec3(5.587566,0.000000,7.239015),
        glm::vec3(4.614967,0.000000,7.896043),
        glm::vec3(3.558999,0.000000,8.426059),
        glm::vec3(2.430575,0.000000,8.818150),
        glm::vec3(1.240605,0.000000,9.061406),
        glm::vec3(0.000000,0.000000,9.144917),
        glm::vec3(-1.240605,0.000000,9.061407),
        glm::vec3(-2.430575,0.000000,8.818151),
        glm::vec3(-3.558999,0.000000,8.426060),
        glm::vec3(-4.614966,0.000000,7.896044),
        glm::vec3(-5.587565,0.000000,7.239016),
        glm::vec3(-6.465885,0.000000,6.465886),
        glm::vec3(-7.239015,0.000000,5.587566),
        glm::vec3(-7.896043,0.000000,4.614967),
        glm::vec3(-8.426059,0.000000,3.558999),
        glm::vec3(-8.818150,0.000000,2.430575),
        glm::vec3(-9.061406,0.000000,1.240605)
    };

    for (int i = 0; i < (sizeof(cam_path) / sizeof(glm::vec3)); i++)
        m_vPathCoord.push_back(cam_path[i]);
}

Path::Path(const std::string& filename, float speed, float initialIndex, bool loop)
{
    OBJFile objloader(filename);
    m_vPathCoord = objloader.objModelList[0]->vertices;

    //forcing y coordinate of path to zero
    for (auto it = m_vPathCoord.begin(); it != m_vPathCoord.end(); it++)
        it->y = 0.0f;

    m_bForward = true;
    m_fIndex = 0.0f;
    m_fInitialIndex = initialIndex;
    m_bLoop = loop;
    m_fSpeed = speed;
    m_name = filename;
}

Path::~Path()
{

}

void Path::GetPosition(glm::vec3& pos, glm::vec3& dir) const
{
    /* algorithm
                 p2
                / \
              /     \
      dir1  /         \ dir2
          /             \
        /                 \
    p1/                     \p3

    dir1 is direction from p1 to p2
    dir2 is direction from p2 to p3

    ~p1 = p1 + dir1*time
    ~p2 = p2 + dir2*time

    object dir is direction from ~p1 to ~p2
    */

    int p1index = static_cast<int>(m_fIndex);

    int p2index;
    int p3index;
    if (m_bForward)
    {
        p2index = p1index + 1;
        p2index = (p2index >= static_cast<int>(m_vPathCoord.size())) ? 0 : p2index;

        p3index = p2index + 1;
        p3index = (p3index >= static_cast<int>(m_vPathCoord.size())) ? 0 : p3index;
    }
    else
    {
        p2index = p1index - 1;
        p2index = (p2index < 0) ? m_vPathCoord.size() - 1 : p2index;

        p3index = p2index - 1;
        p3index = (p3index < 0) ? m_vPathCoord.size() - 1 : p3index;
    }

    glm::vec3 dir1 = m_vPathCoord[p1index] - m_vPathCoord[p2index];
    glm::vec3 dir2 = m_vPathCoord[p2index] - m_vPathCoord[p3index];

    float interpolfactor = m_fIndex - static_cast<float>(p1index);
    glm::vec3 pos1 = m_vPathCoord[p1index] - dir1 * interpolfactor; //interpolate it until next position
    glm::vec3 pos2 = m_vPathCoord[p2index] - dir2 * interpolfactor; //interpolate it until next position

    dir = glm::normalize(pos1 - pos2);
    pos = pos1;

    //std::cout << m_name << " , " << p1index << " , " << p2index << " , " << p3index << " , " << m_fIndex << " , " << interpolfactor << " , " << pos << std::endl;
}

void Path::SetDirectionFlag(bool forward)
{
    m_bForward = forward;
}

void Path::SetSpeed(float speed)
{
    m_fSpeed = speed;
}

void Path::Update(float elapsed)
{
    if (m_bForward)
    {
        float fIndex = m_fIndex + m_fInitialIndex + (m_fSpeed * elapsed);
        if (static_cast<int>(fIndex) >= static_cast<int>(m_vPathCoord.size()))
        {
            m_fIndex = (m_bLoop) ? 0.0f : m_fIndex;
        }
        else
        {
            m_fIndex = fIndex;
        }
    }
    else
    {
        float fIndex = m_fIndex + m_fInitialIndex - (m_fSpeed * elapsed);
        if (static_cast<int>(fIndex) < 0)
        {
            m_fIndex = (m_bLoop) ? m_vPathCoord.size() - 1 : m_fIndex;
        }
        else
        {
            m_fIndex = fIndex;
        }
    }
}
