#pragma once

#include "glm/common.hpp"
#include "glm/fwd.hpp"

#include <string>

struct Actor
{
    std::string name;
    std::string id; 

    glm::vec3 position;
};