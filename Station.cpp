#include "Station.h"

namespace m1 {
    Station::Station(glm::vec3 pos, MeshType type, glm::vec3 col, bool central)
        : position(pos), meshType(type), color(col), isCentral(central)
    {
        hasResource = !central;
        regenerationTimer = 0;
    }

    void Station::Update(float deltaTime) {
        if (!isCentral && !hasResource) {
            regenerationTimer += deltaTime;
            if (regenerationTimer >= 5.0f) {
                hasResource = true;
                regenerationTimer = 0;
            }
        }
    }

    glm::vec3 Station::GetPosition() const {
        return position;
    }

    MeshType Station::GetMeshType() const {
        return meshType;
    }

    glm::vec3 Station::GetColor() const {
        return color;
    }

    bool Station::IsCentral() const {
        return isCentral;
    }
}