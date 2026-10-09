#pragma once

#include <iostream>
#include <glm/glm.hpp>

#define SCREEN_WIDTH 1024
#define SCREEN_HEIGHT 768

#define SCREEN_WIDTH_F (float)SCREEN_WIDTH
#define SCREEN_HEIGHT_F (float)SCREEN_HEIGHT

#define SCREEN_RIGHT(x)    (SCREEN_WIDTH_F - x)
#define SCREEN_LEFT(x)     (x)
#define SCREEN_TOP(x)      (SCREEN_HEIGHT_F - x)
#define SCREEN_BOTTOM(x)   (x)

//#define DEBUG_SHADOW
//#define DRAW_FRUSTUM_CUBES

std::ostream& operator << (std::ostream& out, const glm::vec3& coord);
std::ostream& operator << (std::ostream& out, const glm::vec2& coord);

namespace MathUtil
{
    float AngleBetweenVectors(glm::vec3 v, glm::vec3 forward, glm::vec3 axis);
};
