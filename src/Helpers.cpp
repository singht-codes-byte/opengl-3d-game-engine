#include "Helpers.h"
#include <iomanip>

std::ostream& operator << (std::ostream& out, const glm::vec3& coord)
{
    out << std::fixed << std::setprecision(2) << "[" << coord.x << "," << coord.y << "," << coord.z << "]";
    return out;
}

std::ostream& operator << (std::ostream& out, const glm::vec2& coord)
{
    out << std::fixed << std::setprecision(2) << "[" << coord.x << "," << coord.y << "]";
    return out;
}

float MathUtil::AngleBetweenVectors(glm::vec3 v1, glm::vec3 v2, glm::vec3 refaxis)
{
    float angle;
    //angle = glm::acos(glm::dot(v, forward)) + glm::radians(180.0f);

    glm::vec3 right = glm::cross(refaxis, v2);
    glm::vec3 forward = glm::cross(right, refaxis);

    angle = glm::atan(glm::dot(v1, right), glm::dot(v1, forward));
    return angle;
}

