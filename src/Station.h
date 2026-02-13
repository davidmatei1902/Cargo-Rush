#pragma once
#include "utils/glm_utils.h"
#include "MeshTypes.h"
#include <string>

namespace m1 {
    class Station {
    public:
        Station(glm::vec3 pos, MeshType type, glm::vec3 col, bool central = false);

        void Update(float deltaTime);

        glm::vec3 GetPosition() const;
        MeshType GetMeshType() const;
        glm::vec3 GetColor() const;
        bool IsCentral() const;

        bool hasResource;
        float regenerationTimer;

    private:
        glm::vec3 position;
        MeshType meshType;
        glm::vec3 color;
        bool isCentral;
    };
}