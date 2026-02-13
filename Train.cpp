#include "Train.h"
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtx/compatibility.hpp> 
#include <iostream>
#include <vector>

#include "CargoDeliveryGameController.h"

using namespace m1;

// helper for squared distance
float DistSq(glm::vec3 a, glm::vec3 b) {
    return glm::dot(a - b, a - b);
}

Train::Train(Rail* startRail, CargoDeliveryGameController* ctrl)
    : currentRail(startRail), controller(ctrl), previousRail(nullptr),
    progress(0.0f), speed(50.0f), cruisingSpeed(100.0f),
    scaleFactor(5.0f), angleY(0.0f), isMovingForward(true)
{
    if (currentRail) {
        position = currentRail->p1;
        angleY = currentRail->RotationY();
    }
}

void Train::Update(float deltaTime, glm::vec3 inputDir)
{
    if (!currentRail) return;

    float length = currentRail->Length();
    if (length < 0.01f) return;

    // movement logic
    if (speed > 0.0f) {
        float moveStep = (speed * deltaTime) / length;
        if (isMovingForward) progress += moveStep;
        else                 progress -= moveStep;
    }

    // boundary check for junctions
    bool reachedEnd = isMovingForward && (progress >= 1.0f);
    bool reachedStart = !isMovingForward && (progress <= 0.0f);

    if (reachedEnd || reachedStart) {
        glm::vec3 junctionPoint = reachedEnd ? currentRail->p2 : currentRail->p1;
        std::vector<Rail*> possiblePaths;

        for (Rail* r : currentRail->neighbors) {
            if (r == previousRail) continue;
            if (DistSq(r->p1, junctionPoint) < 0.1f || DistSq(r->p2, junctionPoint) < 0.1f) {
                possiblePaths.push_back(r);
            }
        }

        // case 1: only one path available (continuous auto-pilot)
        if (possiblePaths.size() == 1) {
            Rail* nextRail = possiblePaths[0];
            previousRail = currentRail;
            currentRail = nextRail;

            std::cout << "[GAMEPLAY] Straight Train Track!" << std::endl;
            numberOfRailsTraversed++;

            if (DistSq(currentRail->p1, junctionPoint) < 0.1f) {
                isMovingForward = true; progress = 0.0f;
            }
            else {
                isMovingForward = false; progress = 1.0f;
            }
        }
        // case 2: junction reached (stop and wait for input)
        else {
            speed = 0.0f; // stop train
            progress = reachedEnd ? 1.0f : 0.0f;

            // check user input only at junctions
            if (glm::length(inputDir) > 0.1f && !possiblePaths.empty()) {
                Rail* bestRail = nullptr;
                float maxDot = -2.0f;

                for (Rail* r : possiblePaths) {
                    glm::vec3 railDir;
                    if (DistSq(r->p1, junctionPoint) < 0.1f) railDir = glm::normalize(r->p2 - r->p1);
                    else railDir = glm::normalize(r->p1 - r->p2);

                    float alignment = glm::dot(inputDir, railDir);
                    if (alignment > 0.6f && alignment > maxDot) {
                        maxDot = alignment;
                        bestRail = r;
                    }
                }

                if (bestRail) {
                    previousRail = currentRail;
                    currentRail = bestRail;

                    std::cout << "[GAMEPLAY] Train Track traveled based on direction!" << std::endl;
                    numberOfRailsTraversed++;

                    if (DistSq(currentRail->p1, junctionPoint) < 0.1f) {
                        isMovingForward = true; progress = 0.0f;
                    }
                    else {
                        isMovingForward = false; progress = 1.0f;
                    }
                }
            }
        }
    }

    // adjust speed based on rail type
    switch (currentRail->meshType) {
    case m1::MeshType::RAIL_TUNNEL:
        speed = cruisingSpeed * 0.40f; // slow speed in tunnels
        break;
    case m1::MeshType::RAIL_BRIDGE:
        speed = cruisingSpeed * 0.7f; // medium speed on bridges
        break;
    default:
        speed = cruisingSpeed; // normal speed on ground
        break;
    }

    // update visual position via linear interpolation
    position = glm::lerp(currentRail->p1, currentRail->p2, progress);

    angleY = currentRail->RotationY();
    if (!isMovingForward) angleY += 3.14159f;
}

void Train::Reset(Rail* startRail) {
    currentRail = startRail;
    previousRail = nullptr;
    progress = 0.0f;
    isMovingForward = true;
    speed = cruisingSpeed;
    if (currentRail) {
        position = currentRail->p1;
        angleY = currentRail->RotationY();
    }

    numberOfRailsTraversed = 0;
}

void Train::ChangeScale(float amount) {
    scaleFactor += amount;
    if (scaleFactor < 0.1f) scaleFactor = 0.1f;
}

void Train::Render(const std::unordered_map<std::string, Mesh*>& meshes,
    const std::unordered_map<std::string, Shader*>& shaders,
    const glm::mat4& viewMatrix,
    const glm::mat4& projectionMatrix)
{
    if (meshes.find(MeshNames.at(MeshType::TRAIN_WHEEL)) == meshes.end()) return;
    Shader* shader = shaders.at("VertexColor");

    glm::mat4 trainMatrix = glm::mat4(1);
    trainMatrix = glm::translate(trainMatrix, position + glm::vec3(0, 0.55f * scaleFactor, 0));
    trainMatrix = glm::rotate(trainMatrix, angleY, glm::vec3(0, 1, 0));
    trainMatrix = glm::scale(trainMatrix, glm::vec3(scaleFactor));

    // locomotive wheels
    float locoWheelPositions[] = { -1.1f, -0.4f, 0.3f, 1.0f,};
    for (float xOff : locoWheelPositions) {
        for (int side = -1; side <= 1; side += 2) {
            glm::mat4 modelMatrix = trainMatrix;
            modelMatrix = glm::translate(modelMatrix, glm::vec3(xOff, -0.15f, side * 0.6f));
            modelMatrix = glm::rotate(modelMatrix, RADIANS(90), glm::vec3(1, 0, 0));
            RenderMesh(meshes.at(MeshNames.at(MeshType::TRAIN_WHEEL)), shader, modelMatrix, viewMatrix, projectionMatrix);
        }
    }

    // chassis
    {
        glm::mat4 modelMatrix = trainMatrix;
        modelMatrix = glm::translate(modelMatrix, glm::vec3(-0.1f, 0.15f, 0));
        modelMatrix = glm::scale(modelMatrix, glm::vec3(2.6f, 0.15f, 1.3f));
        RenderMesh(meshes.at(MeshNames.at(MeshType::TRAIN_CHASSIS)), shader, modelMatrix, viewMatrix, projectionMatrix);
    }

    // cabin
    {
        glm::mat4 modelMatrix = trainMatrix;
        modelMatrix = glm::translate(modelMatrix, glm::vec3(-0.9f, 0.75f, 0));
        modelMatrix = glm::scale(modelMatrix, glm::vec3(1.0f, 1.2f, 1.1f));
        RenderMesh(meshes.at(MeshNames.at(MeshType::LOCO_CABIN)), shader, modelMatrix, viewMatrix, projectionMatrix);
    }

    // engine
    {
        glm::mat4 modelMatrix = trainMatrix;
        modelMatrix = glm::translate(modelMatrix, glm::vec3(0.42f, 0.55f, 0));
        modelMatrix = glm::rotate(modelMatrix, RADIANS(90), glm::vec3(0, 0, 1));
        modelMatrix = glm::scale(modelMatrix, glm::vec3(0.8f, 1.6f, 0.8f));
        RenderMesh(meshes.at(MeshNames.at(MeshType::LOCO_ENGINE)), shader, modelMatrix, viewMatrix, projectionMatrix);
    }

    // loco nose (purple part)
    {
        glm::mat4 modelMatrix = trainMatrix;
        modelMatrix = glm::translate(modelMatrix, glm::vec3(1.25f, 0.55f, 0));
        modelMatrix = glm::rotate(modelMatrix, RADIANS(90), glm::vec3(0, 0, 1));
        modelMatrix = glm::scale(modelMatrix, glm::vec3(0.3f, 0.2f, 0.3f));
        RenderMesh(meshes.at(MeshNames.at(MeshType::LOCO_NOSE)), shader, modelMatrix, viewMatrix, projectionMatrix);
    }

    // wagon base matrix (offset -3.5 behind locomotive)
    glm::mat4 wagonBase = trainMatrix;
    wagonBase = glm::translate(wagonBase, glm::vec3(-3.5f, 0, 0));

    // wagon wheels (2 axes)
    float wagonWheelPos[] = { -0.8f, 0.8f };
    for (float xOff : wagonWheelPos) {
        for (int side = -1; side <= 1; side += 2) {
            glm::mat4 modelMatrix = wagonBase;
            modelMatrix = glm::translate(modelMatrix, glm::vec3(xOff, -0.15f, side * 0.6f));
            modelMatrix = glm::rotate(modelMatrix, RADIANS(90), glm::vec3(1, 0, 0));
            RenderMesh(meshes.at(MeshNames.at(MeshType::TRAIN_WHEEL)), shader, modelMatrix, viewMatrix, projectionMatrix);
        }
    }

    // wagon chassis
    {
        glm::mat4 modelMatrix = wagonBase;
        modelMatrix = glm::translate(modelMatrix, glm::vec3(0, 0.15f, 0));
        modelMatrix = glm::scale(modelMatrix, glm::vec3(2.5f, 0.15f, 1.3f));
        RenderMesh(meshes.at(MeshNames.at(MeshType::TRAIN_CHASSIS)), shader, modelMatrix, viewMatrix, projectionMatrix);
    }

    // wagon body (green box)
    {
        glm::mat4 modelMatrix = wagonBase;
        modelMatrix = glm::translate(modelMatrix, glm::vec3(0, 0.75f, 0));
        modelMatrix = glm::scale(modelMatrix, glm::vec3(2.4f, 1.1f, 1.2f));
        RenderMesh(meshes.at(MeshNames.at(MeshType::WAGON_BODY)), shader, modelMatrix, viewMatrix, projectionMatrix);
    }
}

void Train::RenderMesh(Mesh* mesh, Shader* shader, const glm::mat4& modelMatrix,
    const glm::mat4& viewMatrix, const glm::mat4& projectionMatrix)
{
    if (!mesh || !shader || !shader->program) return;
    shader->Use();
    glUniformMatrix4fv(shader->loc_view_matrix, 1, GL_FALSE, glm::value_ptr(viewMatrix));
    glUniformMatrix4fv(shader->loc_projection_matrix, 1, GL_FALSE, glm::value_ptr(projectionMatrix));
    glUniformMatrix4fv(shader->loc_model_matrix, 1, GL_FALSE, glm::value_ptr(modelMatrix));
    mesh->Render();
}