#pragma once
#include "components/simple_scene.h"
#include "components/text_renderer.h"
#include "Camera.h"
#include "Train.h"
#include "Rail.h"
#include "Station.h"
#include <vector>
#include <deque>

namespace m1
{
    class CargoDeliveryGameController : public gfxc::SimpleScene
    {
    public:
        CargoDeliveryGameController();
        ~CargoDeliveryGameController();

        bool GameStarted();

        bool gameStarted = false;

        void Init() override;

    private:
        void FrameStart() override;
        void Update(float deltaTimeSeconds) override;
        void FrameEnd() override;
        void RenderMesh(Mesh* mesh, Shader* shader, const glm::mat4& modelMatrix) override;

        void OnInputUpdate(float deltaTime, int mods) override;
        void OnKeyPress(int key, int mods) override;
        void OnKeyRelease(int key, int mods) override;
        void OnMouseMove(int mouseX, int mouseY, int deltaX, int deltaY) override;
        void OnMouseBtnPress(int mouseX, int mouseY, int button, int mods) override;
        void OnMouseBtnRelease(int mouseX, int mouseY, int button, int mods) override;
        void OnMouseScroll(int mouseX, int mouseY, int offsetX, int offsetY) override;
        void OnWindowResize(int width, int height) override;

        void AddTrack(Rail* rail);
        void GenerateNewCommand();
        void CheckStationCollisions();

		void RenderGameOverScreen();
    protected:
		// camera and projection
        game::Camera* camera;
        glm::mat4 projectionMatrix;
        bool renderCameraTarget;
        float fov;
        float aspect;
        float zNear = 0.01f;
        float zFar = 2000.f;

        // game over screen stats
        size_t numberOfOrdersCompleted = 0;
        size_t totalNumberOfShapesCollected = 0;
        size_t numberOfShapesMissedOnLastOrder = 0;
        size_t numberOfRailsTraversed = 0;

        // text renderer
        gfxc::TextRenderer* textRenderer;

        // train system
        Train* myTrain;
        std::vector<Rail*> tracks;
		glm::vec3 trainInput; // holds WASD normal state + QEZC diagonals state
        Rail* startRail;

		// station and game system
        std::vector<Station*> gameStations;
		std::deque<MeshType> currentCommand; // use deque for easy popping from front and back
        float gameTimer = 60.0f;
        bool gameOver = false;
        bool renderFinishLine = false;

		// visual station positions and colors
        glm::vec3 visualPos0, visualPos1, visualPos2, visualPos3;
        glm::vec3 cubeStationColor, sphereStationColor, pyramidStationColor, cubeCentralStationColor;

		// time system
        float timerSpeedFactor = 1.0f;

		// game background color
        float skyboxRed = 0.53f;
        float skyboxGreen = 0.81f;
        float skyboxBlue = 0.92f;
        float skyboxAlpha = 1.0f;

        // for map (basic length)
        float l = 25.0f;
    };
}