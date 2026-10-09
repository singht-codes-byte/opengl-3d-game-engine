#pragma once

#include "obj_loader.h"

class Path
{
public:
    Path(float speed = 10.0f, float initialIndex = 0.0f, bool loop = true);
    Path(const std::string& filename, float speed = 10.0f, float initialIndex = 0.0f, bool loop = true);
    ~Path();
    void GetPosition(glm::vec3& pos, glm::vec3& dir) const;
    void SetDirectionFlag(bool forward);
    void SetSpeed(float speed);
    void Update(float elapsed);
private:
    float m_fIndex;
    float m_fInitialIndex;
    float m_fSpeed;
    bool m_bForward;
    bool m_bLoop;
    std::vector<glm::vec3> m_vPathCoord;
    std::string m_name;
};
