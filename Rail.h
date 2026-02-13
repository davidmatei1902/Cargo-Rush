#pragma once
#include <glm/glm.hpp>
#include <vector>
#include <cmath>
#include "MeshTypes.h" 

class Rail {
public:
    glm::vec3 p1; // End point 1
    glm::vec3 p2; // End point 2

    m1::MeshType meshType;
    float height;

    // list of all connected rails (regardless of whether they connect at p1 or p2)
    std::vector<Rail*> neighbors;

    Rail(glm::vec3 start, glm::vec3 end, m1::MeshType meshType = m1::MeshType::RAIL_GROUND);

    // bidirectional connection function
    void Connect(Rail* other, bool oneWay = false);

    // helpers
    float Length() const { return glm::distance(p1, p2); }

    // visual direction of the mesh (for static rendering)
    float RotationY() const {
        glm::vec3 dir = glm::normalize(p2 - p1);
        return atan2(dir.x, dir.z) - 1.5708f; // -90 degrees for alignment
    }
};