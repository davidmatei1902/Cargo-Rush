#pragma once
#include "Rail.h"
#include "core/gpu/mesh.h"
#include "core/gpu/shader.h"
#include <unordered_map>
#include <string>

namespace m1 {
    class CargoDeliveryGameController;

    class Train {
    public:
        Rail* currentRail;
        Rail* previousRail; // to prevent instant U-turns on the same track

        CargoDeliveryGameController* controller = nullptr;

        // stats
        int numberOfRailsTraversed = 0;

        float progress;       // 0.0f -> 1.0f
        float speed;          // current speed
        float cruisingSpeed;  // target speed when moving

        // traversal direction on the current rail:
        // true = from p1 to p2
        // false = from p2 to p1
        bool isMovingForward;

        // transform
        glm::vec3 position;
        float angleY;
        float scaleFactor;

        Train(Rail* startRail, CargoDeliveryGameController* ctrl = nullptr);

        // inputDir comes from controller (normalized WASD + QECZ)
        void Update(float deltaTime, glm::vec3 inputDir);

        void Render(const std::unordered_map<std::string, Mesh*>& meshes,
            const std::unordered_map<std::string, Shader*>& shaders,
            const glm::mat4& viewMatrix,
            const glm::mat4& projectionMatrix);

        int getNumberOfRailsTraversed() const { return numberOfRailsTraversed; }

        void Reset(Rail* startRail);
        void ChangeScale(float amount);

    private:
        void RenderMesh(Mesh* mesh, Shader* shader, const glm::mat4& modelMatrix,
            const glm::mat4& viewMatrix, const glm::mat4& projectionMatrix);
    };
}