#include "CargoDeliveryGameController.h"
#include "object3D.h"
#include "MeshTypes.h"
#include <vector>
#include <iostream>
#include <cstdlib> 
#include <ctime>   

using namespace std;
using namespace m1;

CargoDeliveryGameController::CargoDeliveryGameController() {}
CargoDeliveryGameController::~CargoDeliveryGameController() {}

void CargoDeliveryGameController::Init()
{
    gameStarted = false;
    gameOver = false;
    renderFinishLine = false;
    std::cout << "[SYSTEM] Game initialized. Waiting for input..." << std::endl;

    srand(static_cast<unsigned int>(time(0)));

    renderCameraTarget = false;
    camera = new game::Camera();

    float cameraInitX = 0.0f;
    float cameraInitY = 200.0f;
    float cameraInitZ = 200.0f;
    glm::vec3 position = glm::vec3(cameraInitX, cameraInitY, cameraInitZ);

    camera->Set(position, position + glm::vec3(0, 0, -1), glm::vec3(0, 1, 0));
    camera->RotateFirstPerson_OX(-0.9f);

    fov = RADIANS(60);
    aspect = window->props.aspectRatio;
    projectionMatrix = glm::perspective(fov, aspect, zNear, zFar);

    auto resolution = window->GetResolution();
    textRenderer = new gfxc::TextRenderer(window->props.selfDir, resolution.x, resolution.y); //
    string fontPath = PATH_JOIN(window->props.selfDir, "assets", "fonts", "Hack-Bold.ttf");
    textRenderer->Load(fontPath, 18);

    // load custom shader
    {
        Shader * shader = new Shader("VertexColor");

        string shaderPath = PATH_JOIN(window->props.selfDir, "src", "lab_m1", "Tema2", "shaders");

        shader->AddShader(PATH_JOIN(shaderPath, "VertexShader.glsl"), GL_VERTEX_SHADER);
        shader->AddShader(PATH_JOIN(shaderPath, "FragmentShader.glsl"), GL_FRAGMENT_SHADER);

        shader->CreateAndLink();

        shaders[shader->GetName()] = shader;

        std::cout << "[SYSTEM] Custom VertexColor shader loaded successfully." << std::endl;
    }

    ////////////////////////////////////////////////////////////////
    // CONFIGURATION
    ////////////////////////////////////////////////////////////////

    float groundLen = 450.0f;
    glm::vec3 groundColor = glm::vec3(0.0f, 0.7f, 0.07f);

    float wheelRadius = 0.3f;
    float wheelWidth = 0.2f;
    glm::vec3 wheelColor = glm::vec3(0.9f, 0.1f, 0.1f);
    glm::vec3 chassisColor = glm::vec3(1.0f, 0.9f, 0.0f);

    float engineRadius = 0.5f;
    float engineLength = 1.0f;
    glm::vec3 engineColor = glm::vec3(0.1f, 0.1f, 0.9f);

    glm::vec3 cabinColor = glm::vec3(0.1f, 0.9f, 0.1f);
    glm::vec3 wagonColor = glm::vec3(0.1f, 0.9f, 0.1f);

    glm::vec3 noseColor = glm::vec3(1.0f, 0.0f, 0.9f); // pink

    float railLen = .9f;
    float railWidth = 4.f;
    float railHeight = 2.f;


    glm::vec3 groundRailColor = glm::vec3(1.f, 1.f, 1.f);
    glm::vec3 bridgeRailColor = glm::vec3(0.3f, 0.3f, 0.3f);
    glm::vec3 tunnelRailColor = glm::vec3(0.6f, 0.4f, 0.2f);

    cubeCentralStationColor = glm::vec3(0.2f, 0.2f, 0.5f);
    cubeStationColor = glm::vec3(1.0f, 0.9f, 0.f);
    sphereStationColor = glm::vec3(1.f, 0.5f, 0.0f);
    pyramidStationColor = glm::vec3(1.0f, 0.75f, 0.8f);

    float waterLevelHeight = 0.5f;

    ////////////////////////////////////////////////////////////////
    // MESH CREATION
    ////////////////////////////////////////////////////////////////

	// ground platform
    AddMeshToList(object3D::CreateRectangle(MeshNames.at(MeshType::GROUND_PLATFORM), glm::vec3(0, 0, 0), groundLen, groundLen, 0.1f, groundColor, true));

	// finish circle
    float finishCircleRadius = 2.5f;
    float finishCircleHeight = 0.2f;
    glm::vec3 finishCircleColor = glm::vec3(1.0f, 0.0f, 0.0f);
    glm::vec3 finishCircleCenter = glm::vec3(0, 0.15 * l, 0);
    AddMeshToList(object3D::CreateCylinder(MeshNames.at(MeshType::FINISH_CIRCLE), finishCircleCenter, finishCircleRadius, finishCircleHeight, 32, finishCircleColor, true));

	// water bodies
    AddMeshToList(object3D::CreateRectangle(MeshNames.at(MeshType::RIVER_WEST_SECTION_1), glm::vec3(-6.5 * l, waterLevelHeight, 0.5 * l), 3.6f * l, 10.0f, 0.1f, glm::vec3(0.01f, 1.f, 1.f), true));
    AddMeshToList(object3D::CreateRectangle(MeshNames.at(MeshType::RIVER_WEST_SECTION_2), glm::vec3(-3 * l, waterLevelHeight, 1.5 * l), 1.8f * l, 6.0f, 0.1f, glm::vec3(0.01f, 1.f, 1.f), true));
    AddMeshToList(object3D::CreateRectangle(MeshNames.at(MeshType::RIVER_WEST_SECTION_3), glm::vec3(-2.4 * l, waterLevelHeight, 3 * l), 1.89f * l, 6.0f, 0.1f, glm::vec3(0.01f, 1.f, 1.f), true));
    AddMeshToList(object3D::CreateRectangle(MeshNames.at(MeshType::RIVER_WEST_SECTION_4), glm::vec3(-1.5 * l, waterLevelHeight, 4.8 * l), 2.65f * l, 6.0f, 0.1f, glm::vec3(0.01f, 1.f, 1.f), true));
    AddMeshToList(object3D::CreateRectangle(MeshNames.at(MeshType::RIVER_WEST_SECTION_5), glm::vec3(-0.6 * l, waterLevelHeight, 8 * l), 4.7f * l, 6.0f, 0.1f, glm::vec3(0.01f, 1.f, 1.f), true));
    AddMeshToList(object3D::CreateRectangle(MeshNames.at(MeshType::RIVER_WEST_SECTION_6), glm::vec3(-3.5 * l, waterLevelHeight, -0.5 * l), 3.06f * l, 6.0f, 0.1f, glm::vec3(0.01f, 1.f, 1.f), true));
    AddMeshToList(object3D::CreateRectangle(MeshNames.at(MeshType::RIVER_WEST_SECTION_7), glm::vec3(-3.5 * l, waterLevelHeight, -2.5 * l), 2.9f * l, 6.0f, 0.1f, glm::vec3(0.01f, 1.f, 1.f), true));
    AddMeshToList(object3D::CreateRectangle(MeshNames.at(MeshType::RIVER_WEST_SECTION_8), glm::vec3(-4.5 * l, waterLevelHeight, -5 * l), 3.115f * l, 6.0f, 0.1f, glm::vec3(0.01f, 1.f, 1.f), true));
    AddMeshToList(object3D::CreateRectangle(MeshNames.at(MeshType::RIVER_EAST_SECTION_1), glm::vec3(3.5 * l, waterLevelHeight, 3 * l), 14.07f * l, 6.0f, 0.1f, glm::vec3(0.01f, 1.f, 1.f), true));
    AddMeshToList(object3D::CreateRectangle(MeshNames.at(MeshType::RIVER_EAST_SECTION_2), glm::vec3(4.5 * l, waterLevelHeight, -5 * l), 2.95f * l, 6.0f, 0.1f, glm::vec3(0.01f, 1.f, 1.f), true));
    AddMeshToList(object3D::CreateCylinder(MeshNames.at(MeshType::LAKE), glm::vec3(-4 * l, waterLevelHeight, 0.5 * l), 30.f, 3.2f, 30, glm::vec3(0.01f, 1.f, 1.f), true));

    // mountain body
    AddMeshToList(object3D::CreateRectangle(MeshNames.at(MeshType::MOUNTAIN), glm::vec3(-0.7f * l, 0.0f, -0.5f * l), 3.1f * l, 4.0f * l, 0.1f, glm::vec3(0.4f, 0.25f, 0.1f), true));

	// train components - wheels, chassis, engine, nose, cabin, wagon
    AddMeshToList(object3D::CreateCylinder(MeshNames.at(MeshType::TRAIN_WHEEL), glm::vec3(0), wheelRadius, wheelWidth, 30, wheelColor, true));
    AddMeshToList(object3D::CreateCube(MeshNames.at(MeshType::TRAIN_CHASSIS), glm::vec3(0), 1.0f, chassisColor, true));
    AddMeshToList(object3D::CreateCylinder(MeshNames.at(MeshType::LOCO_ENGINE), glm::vec3(0), engineRadius, engineLength, 30, engineColor, true));
    AddMeshToList(object3D::CreateCylinder(MeshNames.at(MeshType::LOCO_NOSE), glm::vec3(0), 0.2f, 0.3f, 30, noseColor, true));
    AddMeshToList(object3D::CreateCube(MeshNames.at(MeshType::LOCO_CABIN), glm::vec3(0), 1.0f, cabinColor, true));
    AddMeshToList(object3D::CreateCube(MeshNames.at(MeshType::WAGON_BODY), glm::vec3(0), 1.0f, wagonColor, true));
    AddMeshToList(object3D::CreateCube(MeshNames.at(MeshType::CUBE), glm::vec3(0), 1.0f, glm::vec3(0.5f, 0.5f, 0.5f), true));
    AddMeshToList(object3D::CreateTrack(MeshNames.at(MeshType::RAIL_GROUND), glm::vec3(0, 5.f, 0), railLen, railWidth, railHeight, groundRailColor));
    AddMeshToList(object3D::CreateTrack(MeshNames.at(MeshType::RAIL_BRIDGE), glm::vec3(0, 5.f, 0), railLen, railWidth, railHeight, bridgeRailColor));
    AddMeshToList(object3D::CreateTrack(MeshNames.at(MeshType::RAIL_TUNNEL), glm::vec3(0, 5.f, 0), railLen, railWidth, railHeight, tunnelRailColor));

	// station shapes
    AddMeshToList(object3D::CreateCube(MeshNames.at(MeshType::CUBE_CENTRAL_STATION), glm::vec3(0), 0.5f * l, cubeCentralStationColor, true));
    AddMeshToList(object3D::CreateCube(MeshNames.at(MeshType::CUBE_STATION), glm::vec3(0), 0.8f * l, cubeStationColor, true));
    AddMeshToList(object3D::CreateSphere(MeshNames.at(MeshType::SPHERE_STATION), glm::vec3(0), 0.4f * l, 32, 32, sphereStationColor, true));
    AddMeshToList(object3D::CreatePyramid(MeshNames.at(MeshType::PYRAMID_STATION), glm::vec3(0), 0.8f * l, 0.8f * l, pyramidStationColor, true));

	// station colliders - almost invisible
    AddMeshToList(object3D::CreateCube(MeshNames.at(MeshType::CUBE_CENTRAL_STATION_COLLIDER), glm::vec3(0), 0.1f, cubeCentralStationColor, true));
    AddMeshToList(object3D::CreateCube(MeshNames.at(MeshType::CUBE_STATION_COLLIDER), glm::vec3(0), 0.1f, cubeStationColor, true));
    AddMeshToList(object3D::CreateSphere(MeshNames.at(MeshType::SPHERE_STATION_COLLIDER), glm::vec3(0), 0.05f, 8, 8, sphereStationColor, true));
    AddMeshToList(object3D::CreatePyramid(MeshNames.at(MeshType::PYRAMID_STATION_COLLIDER), glm::vec3(0), 0.1f, 0.1f, pyramidStationColor, true));

	// station order shapes (visual aid)    
    AddMeshToList(object3D::CreateCube(MeshNames.at(MeshType::CUBE_ORDER), glm::vec3(0), 1.0f, cubeStationColor, true));
    AddMeshToList(object3D::CreateSphere(MeshNames.at(MeshType::SPHERE_ORDER), glm::vec3(0), 0.5f, 32, 32, sphereStationColor, true));
    AddMeshToList(object3D::CreatePyramid(MeshNames.at(MeshType::PYRAMID_ORDER), glm::vec3(0), 1.0f, 1.0f, pyramidStationColor, true));

    AddMeshToList(object3D::CreateRectangle(MeshNames.at(MeshType::GAME_LOST_SCREEN_OVERLAY), glm::vec3(0, 0, 0), 1, 1, 0.1f, glm::vec3(0.5f), true));

    ////////////////////////////////////////////////////////////////
	// MAP CREATION AND INITIALIZATION
    ////////////////////////////////////////////////////////////////

	// station positions (colliders)
    glm::vec3 station0 = glm::vec3(-4 * l, 0, 6 * l);
    glm::vec3 station1 = glm::vec3(0, 0, -5 * l);
    glm::vec3 station2 = glm::vec3(-7 * l, 0, -3 * l);
    glm::vec3 station3 = glm::vec3(7 * l, 0, -3 * l);

	// actual shape station positions (for visual aid)
    float offsetVal = 0.5f * l;
    visualPos0 = station0 + glm::vec3(offsetVal, 0, offsetVal);
    visualPos1 = station1 + glm::vec3(0, 0, -offsetVal);
    visualPos2 = station2 + glm::vec3(-offsetVal, 0, 0);
    visualPos3 = station3 + glm::vec3(offsetVal, 0, 0);

    gameStations.push_back(new Station(station0, MeshType::CUBE_CENTRAL_STATION_COLLIDER, cubeCentralStationColor, true));
    gameStations.push_back(new Station(station1, MeshType::CUBE_STATION_COLLIDER, cubeStationColor));
    gameStations.push_back(new Station(station2, MeshType::SPHERE_STATION_COLLIDER, sphereStationColor));
    gameStations.push_back(new Station(station3, MeshType::PYRAMID_STATION_COLLIDER, pyramidStationColor));

    GenerateNewCommand();

	// track layout points
    glm::vec3 p1 = glm::vec3(-4 * l, 0, 7 * l), p2 = glm::vec3(-4 * l, 0, 5 * l), p3 = glm::vec3(-5 * l, 0, 5 * l), p4 = glm::vec3(-5 * l, 0, 6 * l), p5 = glm::vec3(-4 * l, 0, 4 * l), p6 = glm::vec3(-3 * l, 0, 4 * l), p7 = glm::vec3(-4 * l, 0, 3 * l), p8 = glm::vec3(-3 * l, 0, 3 * l), p9 = glm::vec3(-2 * l, 0, 3 * l), p10 = glm::vec3(-5 * l, 0, 4 * l);
    glm::vec3 p11 = glm::vec3(-6 * l, 0, 3 * l), p12 = glm::vec3(-6 * l, 0, 4 * l), p13 = glm::vec3(-6 * l, 0, 5 * l), p14 = glm::vec3(-6 * l, 0, 2 * l), p15 = glm::vec3(-6 * l, 0, l), p16 = glm::vec3(-6 * l, 0, 0), p17 = glm::vec3(-6 * l, 0, -l), p18 = glm::vec3(-7 * l, 0, l), p19 = glm::vec3(-7 * l, 0, 0), p20 = glm::vec3(-6 * l, 0, -2 * l);
    glm::vec3 p21 = glm::vec3(-5 * l, 0, -2 * l), p22 = glm::vec3(-4 * l, 0, -2 * l), p23 = glm::vec3(-6 * l, 0, -3 * l), p24 = glm::vec3(-7 * l, 0, -2 * l), p25 = glm::vec3(-7 * l, 0, -4 * l), p26 = glm::vec3(-7 * l, 0, -5 * l), p27 = glm::vec3(-5 * l, 0, 3 * l), p28 = glm::vec3(-6 * l, 0, -5 * l), p29 = glm::vec3(-5 * l, 0, -5 * l), p30 = glm::vec3(-4 * l, 0, -5 * l);
    glm::vec3 p31 = glm::vec3(-3 * l, 0, -5 * l), p32 = glm::vec3(-2 * l, 0, -5 * l), p33 = glm::vec3(-1 * l, 0, -5 * l), p34 = glm::vec3(l, 0, -5 * l), p35 = glm::vec3(0, 0, -4 * l), p36 = glm::vec3(l, 0, -4 * l), p37 = glm::vec3(0, 0, -3 * l), p38 = glm::vec3(-l, 0, -4 * l), p39 = glm::vec3(-2 * l, 0, -3 * l), p40 = glm::vec3(-3 * l, 0, -3 * l);
    glm::vec3 p41 = glm::vec3(2 * l, 0, -4 * l), p42 = glm::vec3(3 * l, 0, -3 * l), p43 = glm::vec3(4 * l, 0, -3 * l), p44 = glm::vec3(5 * l, 0, -3 * l), p45 = glm::vec3(6 * l, 0, -3 * l), p46 = glm::vec3(7 * l, 0, -4 * l), p47 = glm::vec3(6 * l, 0, -4 * l), p48 = glm::vec3(6 * l, 0, -5 * l), p49 = glm::vec3(5 * l, 0, -5 * l), p50 = glm::vec3(4 * l, 0, -5 * l);
    glm::vec3 p51 = glm::vec3(3 * l, 0, -5 * l), p52 = glm::vec3(2 * l, 0, -3 * l), p53 = glm::vec3(l, 0, -2 * l), p54 = glm::vec3(0, 0, -2 * l), p55 = glm::vec3(-l, 0, -l), p56 = glm::vec3(-2 * l, 0, 0), p57 = glm::vec3(-2 * l, 0, l), p58 = glm::vec3(-l, 0, 2 * l), p59 = glm::vec3(-l, 0, 3 * l), p60 = glm::vec3(-l, 0, 4 * l);
    glm::vec3 p61 = glm::vec3(-2 * l, 0, 5 * l), p62 = glm::vec3(-2 * l, 0, 6 * l), p63 = glm::vec3(0, 0, 3 * l), p64 = glm::vec3(0, 0, 2 * l), p65 = glm::vec3(0, 0, 1 * l), p66 = glm::vec3(0, 0, 0), p67 = glm::vec3(0, 0, -l), p68 = glm::vec3(2 * l, 0, -5 * l), p69 = glm::vec3(7 * l, 0, -2 * l), p70 = glm::vec3(6 * l, 0, -l);
    glm::vec3 p71 = glm::vec3(6 * l, 0, 0), p72 = glm::vec3(7 * l, 0, 0), p73 = glm::vec3(7 * l, 0, -l), p74 = glm::vec3(6 * l, 0, -2 * l), p75 = glm::vec3(4 * l, 0, -2 * l), p76 = glm::vec3(4 * l, 0, -l), p77 = glm::vec3(4 * l, 0, 0), p78 = glm::vec3(5 * l, 0, 0), p79 = glm::vec3(6 * l, 0, l), p80 = glm::vec3(5 * l, 0, l);
    glm::vec3 p81 = glm::vec3(4 * l, 0, l), p82 = glm::vec3(3 * l, 0, l), p83 = glm::vec3(2 * l, 0, l), p84 = glm::vec3(2 * l, 0, 2 * l), p85 = glm::vec3(2 * l, 0, 3 * l), p86 = glm::vec3(3 * l, 0, 0), p87 = glm::vec3(2 * l, 0, 0), p88 = glm::vec3(l, 0, 0), p89 = glm::vec3(l, 0, 3 * l), p90 = glm::vec3(0, 0, 4 * l);

	// track layout rails
    std::vector<Rail*> allRails = {
        new Rail(p1, station0, MeshType::RAIL_GROUND), new Rail(station0, p2, MeshType::RAIL_GROUND), new Rail(p2, p3, MeshType::RAIL_GROUND), new Rail(p3, p4, MeshType::RAIL_GROUND), new Rail(p4, station0, MeshType::RAIL_GROUND),
        new Rail(p2, p5, MeshType::RAIL_GROUND), new Rail(p2, p6, MeshType::RAIL_GROUND), new Rail(p6, p9, MeshType::RAIL_BRIDGE), new Rail(p5, p7, MeshType::RAIL_GROUND), new Rail(p7, p8, MeshType::RAIL_GROUND),
        new Rail(p8, p9, MeshType::RAIL_BRIDGE), new Rail(p3, p10, MeshType::RAIL_GROUND), new Rail(p10, p11, MeshType::RAIL_GROUND), new Rail(p11, p12, MeshType::RAIL_GROUND), new Rail(p12, p13, MeshType::RAIL_GROUND),
        new Rail(p13, p3, MeshType::RAIL_GROUND), new Rail(p11, p14, MeshType::RAIL_GROUND), new Rail(p14, p15, MeshType::RAIL_GROUND), new Rail(p18, p14, MeshType::RAIL_GROUND), new Rail(p19, p18, MeshType::RAIL_BRIDGE),
        new Rail(p15, p16, MeshType::RAIL_BRIDGE), new Rail(p17, p19, MeshType::RAIL_GROUND), new Rail(p16, p17, MeshType::RAIL_GROUND), new Rail(p17, p20, MeshType::RAIL_GROUND), new Rail(p20, p21, MeshType::RAIL_GROUND),
        new Rail(p21, p22, MeshType::RAIL_BRIDGE), new Rail(p23, station2, MeshType::RAIL_GROUND), new Rail(p24, p20, MeshType::RAIL_GROUND), new Rail(station2, p24, MeshType::RAIL_GROUND), new Rail(p24, p17, MeshType::RAIL_GROUND),
        new Rail(p25, station2, MeshType::RAIL_GROUND), new Rail(p26, p25, MeshType::RAIL_GROUND), new Rail(p14, p27, MeshType::RAIL_GROUND), new Rail(p27, p7, MeshType::RAIL_GROUND), new Rail(p20, p23, MeshType::RAIL_GROUND),
        new Rail(p22, p40, MeshType::RAIL_BRIDGE), new Rail(p40, p39, MeshType::RAIL_BRIDGE), new Rail(p39, p38, MeshType::RAIL_GROUND), new Rail(p38, p35, MeshType::RAIL_GROUND), new Rail(p37, p35, MeshType::RAIL_GROUND),
        new Rail(p35, p36, MeshType::RAIL_GROUND), new Rail(p35, station1, MeshType::RAIL_GROUND), new Rail(p34, station1, MeshType::RAIL_GROUND), new Rail(station1, p33, MeshType::RAIL_GROUND), new Rail(p33, p32, MeshType::RAIL_GROUND),
        new Rail(p32, p31, MeshType::RAIL_GROUND), new Rail(p31, p30, MeshType::RAIL_BRIDGE), new Rail(p30, p29, MeshType::RAIL_BRIDGE), new Rail(p29, p28, MeshType::RAIL_BRIDGE), new Rail(p28, p26, MeshType::RAIL_GROUND),
        new Rail(p33, p38, MeshType::RAIL_GROUND), new Rail(p36, p41, MeshType::RAIL_GROUND), new Rail(p41, p68, MeshType::RAIL_GROUND), new Rail(p68, p34, MeshType::RAIL_GROUND), new Rail(p41, p42, MeshType::RAIL_GROUND),
        new Rail(p42, p43, MeshType::RAIL_BRIDGE), new Rail(p43, p44, MeshType::RAIL_GROUND), new Rail(p44, p45, MeshType::RAIL_GROUND), new Rail(p45, p69, MeshType::RAIL_GROUND), new Rail(p69, station3, MeshType::RAIL_GROUND),
        new Rail(p45, station3, MeshType::RAIL_GROUND), new Rail(station3, p46, MeshType::RAIL_GROUND), new Rail(p46, p47, MeshType::RAIL_GROUND), new Rail(p47, p45, MeshType::RAIL_GROUND), new Rail(p46, p48, MeshType::RAIL_GROUND),
        new Rail(p48, p49, MeshType::RAIL_BRIDGE), new Rail(p49, p50, MeshType::RAIL_BRIDGE), new Rail(p50, p51, MeshType::RAIL_BRIDGE), new Rail(p51, p68, MeshType::RAIL_GROUND), new Rail(p52, p42, MeshType::RAIL_GROUND),
        new Rail(p53, p52, MeshType::RAIL_GROUND), new Rail(p54, p53, MeshType::RAIL_TUNNEL), new Rail(p54, p37, MeshType::RAIL_TUNNEL), new Rail(p54, p55, MeshType::RAIL_TUNNEL), new Rail(p55, p56, MeshType::RAIL_TUNNEL),
        new Rail(p56, p57, MeshType::RAIL_TUNNEL), new Rail(p57, p58, MeshType::RAIL_TUNNEL), new Rail(p58, p59, MeshType::RAIL_GROUND), new Rail(p59, p60, MeshType::RAIL_GROUND), new Rail(p60, p61, MeshType::RAIL_BRIDGE),
        new Rail(p61, p62, MeshType::RAIL_GROUND), new Rail(p62, station0, MeshType::RAIL_GROUND), new Rail(p9, p59, MeshType::RAIL_GROUND), new Rail(p59, p63, MeshType::RAIL_GROUND), new Rail(p63, p64, MeshType::RAIL_GROUND),
        new Rail(p64, p65, MeshType::RAIL_TUNNEL), new Rail(p65, p66, MeshType::RAIL_TUNNEL), new Rail(p66, p67, MeshType::RAIL_TUNNEL), new Rail(p67, p54, MeshType::RAIL_TUNNEL), new Rail(p69, p70, MeshType::RAIL_GROUND),
        new Rail(p70, p71, MeshType::RAIL_GROUND), new Rail(p71, p72, MeshType::RAIL_GROUND), new Rail(p72, p73, MeshType::RAIL_GROUND), new Rail(p73, p69, MeshType::RAIL_GROUND), new Rail(p69, p74, MeshType::RAIL_GROUND),
        new Rail(p70, p74, MeshType::RAIL_GROUND), new Rail(p74, p45, MeshType::RAIL_GROUND), new Rail(p75, p76, MeshType::RAIL_GROUND), new Rail(p76, p77, MeshType::RAIL_GROUND), new Rail(p66, p88, MeshType::RAIL_TUNNEL),
        new Rail(p88, p87, MeshType::RAIL_GROUND), new Rail(p87, p86, MeshType::RAIL_GROUND), new Rail(p86, p77, MeshType::RAIL_BRIDGE), new Rail(p77, p78, MeshType::RAIL_GROUND), new Rail(p78, p71, MeshType::RAIL_GROUND),
        new Rail(p43, p75, MeshType::RAIL_GROUND), new Rail(p71, p79, MeshType::RAIL_GROUND), new Rail(p79, p80, MeshType::RAIL_GROUND), new Rail(p80, p81, MeshType::RAIL_GROUND), new Rail(p81, p82, MeshType::RAIL_BRIDGE),
        new Rail(p82, p83, MeshType::RAIL_GROUND), new Rail(p83, p84, MeshType::RAIL_GROUND), new Rail(p84, p85, MeshType::RAIL_GROUND), new Rail(p85, p89, MeshType::RAIL_GROUND), new Rail(p89, p63, MeshType::RAIL_GROUND),
        new Rail(p63, p90, MeshType::RAIL_GROUND), new Rail(p90, p60, MeshType::RAIL_GROUND)
    };

	// connect rails based on proximity
    float epsilon = 0.1f;
    for (size_t i = 0; i < allRails.size(); ++i) {
        for (size_t j = i + 1; j < allRails.size(); ++j) {
            Rail* rA = allRails[i];
            Rail* rB = allRails[j];
            bool connected = false;
            if (glm::distance(rA->p1, rB->p1) < epsilon) connected = true;
            else if (glm::distance(rA->p1, rB->p2) < epsilon) connected = true;
            else if (glm::distance(rA->p2, rB->p1) < epsilon) connected = true;
            else if (glm::distance(rA->p2, rB->p2) < epsilon) connected = true;

            if (connected) {
                bool isStartRail = (rA == allRails[0]);
                rA->Connect(rB, isStartRail);
            }
        }
    }


    for (Rail* r : allRails) { AddTrack(r); }

    // starting rail - r0
    this->startRail = allRails[0];

    if (this->startRail != nullptr) {
        myTrain = new Train(this->startRail, this);
        std::cout << "[SYSTEM] Train instantiated successfully!" << std::endl;
    }
}

void CargoDeliveryGameController::GenerateNewCommand() {
    std::cout << "[GAMEPLAY] Generating new command list..." << std::endl;
    currentCommand.clear();
    renderFinishLine = false;
    MeshType types[] = {
        MeshType::CUBE_STATION_COLLIDER,
        MeshType::SPHERE_STATION_COLLIDER,
        MeshType::PYRAMID_STATION_COLLIDER
    };

	// order with random types
    for (int i = 0; i < 5; i++) {
        currentCommand.push_back(types[rand() % 3]);
    }
}

void CargoDeliveryGameController::CheckStationCollisions() {
    if (!myTrain || gameOver) return;

    for (Station* s : gameStations) {
        float dist = glm::distance(myTrain->position, s->GetPosition());
        float MIN_RANGE = 15.0f;

		// skip if not in collision range
        if (dist > MIN_RANGE) {
            continue;
        }

        // logic for central station - complete order
        if (s->IsCentral()) {
			// Check for order completion
            if (!currentCommand.empty()) {
                continue;
            }

            std::cout << "[GAMEPLAY] Order delivered! Resetting game..." << std::endl;


            numberOfOrdersCompleted++;
            GenerateNewCommand();
            gameTimer = 60.0f;
            for (Station* station : gameStations) station->hasResource = true;
        }
		// logic for other stations - collect item
        else if (s->hasResource) {

			// no items left to collect
            if (currentCommand.empty())
                return;

            // front == back -> just pop front
            if (currentCommand.size() == 1)
            {
                if (s->GetMeshType() == currentCommand.front())
                {
                    std::cout << "[GAMEPLAY] Item collected!\n";
                    totalNumberOfShapesCollected++;

                    currentCommand.pop_front();
                    s->hasResource = false;
                    renderFinishLine = true;
                }

                return;
            }

			// more than one element -> check both ends
            if (s->GetMeshType() == currentCommand.front())
            {
                std::cout << "[GAMEPLAY] Item collected!\n";
                totalNumberOfShapesCollected++;

                currentCommand.pop_front();
                s->hasResource = false;
            }
            else if (s->GetMeshType() == currentCommand.back())
            {
                std::cout << "[GAMEPLAY] Item collected!\n";
                totalNumberOfShapesCollected++;

                currentCommand.pop_back();
                s->hasResource = false;
            }

			// check if order is complete -> show finish line
            if (currentCommand.empty())
                renderFinishLine = true;
        }
    }
}

bool CargoDeliveryGameController::GameStarted() { return gameStarted; }

void CargoDeliveryGameController::AddTrack(Rail* rail) { tracks.push_back(rail); }

void CargoDeliveryGameController::FrameStart()
{
    glClearColor(skyboxRed, skyboxGreen, skyboxBlue, skyboxAlpha);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glm::ivec2 resolution = window->GetResolution();
    glViewport(0, 0, resolution.x, resolution.y);
}

void CargoDeliveryGameController::FrameEnd()
{
	//DrawCoordinateSystem(camera->GetViewMatrix(), projectionMatrix);
}

void CargoDeliveryGameController::RenderGameOverScreen()
{
    glm::ivec2 resolution = window->GetResolution();

    // GRAY OVERLAY RENDERER
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDisable(GL_DEPTH_TEST);

    // build the view-aligned rotation matrix using the camera vectors
    glm::mat4 viewRotation = glm::mat4(1);
    viewRotation[0] = glm::vec4(camera->right, 0);
    viewRotation[1] = glm::vec4(camera->up, 0);
    viewRotation[2] = glm::vec4(-camera->forward, 0);

    // position the overlay plane directly in front of the camera
    glm::mat4 overlayMatrix = glm::translate(glm::mat4(1), camera->position + camera->forward * 0.5f);
    overlayMatrix *= viewRotation;

    // scale the overlay to cover the screen
    overlayMatrix = glm::scale(overlayMatrix, glm::vec3(2.0f));

    // render the full-screen gray overlay mesh
    RenderMesh(meshes[MeshNames.at(MeshType::GAME_LOST_SCREEN_OVERLAY)], shaders["VertexColor"], overlayMatrix);

    // restore render state
    glEnable(GL_DEPTH_TEST);
    glDisable(GL_BLEND);



    // GAME OVER TEXT RENDERER
    float centerX = (float)resolution.x / 2.0f;
    float centerY = (float)resolution.y / 2.0f;

    // game over texts
    textRenderer->RenderText("GAME OVER!", centerX - 90.0f, centerY - 280.0f, 1.5f, glm::vec3(1, 0, 0));
    textRenderer->RenderText("Time out.", centerX - 60.0f, centerY - 250.0f, 1.0f, glm::vec3(1, 0, 0));

    // stats header
    textRenderer->RenderText("Stats ", centerX - 40.0f, centerY - 200.0f, 1.2f, glm::vec3(0, 0, 0));

    // stats details
    string numberOfOrdersCompletedString = "Number of Orders Completed: " + to_string(numberOfOrdersCompleted);
    textRenderer->RenderText(numberOfOrdersCompletedString, centerX - 150.0f, centerY - 170.0f, 0.8f, glm::vec3(1, 1, 1));

    string totalNumberOfShapesCollectedString = "Total Number of Shapes Collected: " + to_string(totalNumberOfShapesCollected);
    textRenderer->RenderText(totalNumberOfShapesCollectedString, centerX - 170.0f, centerY - 150.0f, 0.8f, glm::vec3(1, 1, 1));

    numberOfShapesMissedOnLastOrder = currentCommand.size();
    string numberOfShapesMissedOnLastOrderString = "Number of Shapes Missed On Last Order: " + to_string(numberOfShapesMissedOnLastOrder);
    textRenderer->RenderText(numberOfShapesMissedOnLastOrderString, centerX - 190.0f, centerY - 110.0f, 0.8f, glm::vec3(1, 1, 1));

    numberOfRailsTraversed = myTrain->getNumberOfRailsTraversed();
    string numberOfRailsTraversedString = "Number of Rails Traversed: " + to_string(numberOfRailsTraversed);
    textRenderer->RenderText(numberOfRailsTraversedString, centerX - 145.0f, centerY - 90.0f, 0.8f, glm::vec3(1, 1, 1));

    string ratingString = "Rating based on your performance ";
    textRenderer->RenderText(ratingString, centerX - 220.0f, centerY + 10.0f, 1.2f, glm::vec3(0, 0, 0));

    // congrats based on number of orders completed - (0,1) - Boo, (2,3) - Not bad, (4+) - Great job
    if (numberOfOrdersCompleted < 2 && numberOfOrdersCompleted >= 0) {
        textRenderer->RenderText("Boo!! You could've done better! :/", centerX - 280.0f, centerY + 70.0f, 1.5f, glm::vec3(1, 0, 0));
    }
    if (numberOfOrdersCompleted < 4 && numberOfOrdersCompleted >= 2)
    {
        textRenderer->RenderText("Not bad! You have potential! :)", centerX - 250.0f, centerY + 70.0f, 1.5f, glm::vec3(0, 0, 0.6f));
    }
    if (numberOfOrdersCompleted >= 4)
    {
        textRenderer->RenderText("Great job! You're a pro! :D", centerX - 230.0f, centerY + 70.0f, 1.5f, glm::vec3(0, 1, 1));
    }

    // restart instruction footer
    textRenderer->RenderText("Press R to restart", centerX - 90.0f, centerY + 280.0f, 0.8f, glm::vec3(0.8f, 0.8f, 0.8f));
}

void CargoDeliveryGameController::Update(float deltaTimeSeconds)
{
    // update time if player provided input
    if (gameStarted) {
        float oldTimer = gameTimer;
        gameTimer -= timerSpeedFactor * deltaTimeSeconds;

		// 10 second interval check
        int oldThreshold = (int)(oldTimer / 10);
        int newThreshold = (int)(gameTimer / 10);

        if (oldThreshold > newThreshold || oldTimer == 60.0f) {
            // cap the threshold (ex. 19.9 -> 20) and print it
            int displayTime = oldThreshold * 10;
            if (displayTime > 0) {
                std::cout << "[TIME] " << displayTime << " seconds remaining!" << std::endl;
            }
        }

        if (gameTimer < 0) {
            std::cout << "[SYSTEM] Game Over - Time Out!" << std::endl;

			gameStarted = false;
            gameTimer = 0;
            gameOver = true;
        }
    }

	// render and update the train
    if (myTrain) {
        myTrain->Update(deltaTimeSeconds, trainInput);
        myTrain->Render(meshes, shaders, camera->GetViewMatrix(), projectionMatrix);
        CheckStationCollisions();
    }

    for (Station* s : gameStations) s->Update(deltaTimeSeconds);

    // shader init
    float timerFactor = 1.0f - (glm::clamp(gameTimer, 0.0f, 60.0f) / 60.0f);
    Shader* colorShader = shaders["VertexColor"];
    if (!colorShader) return;
    colorShader->Use();

	// render central station with shader effect
    glm::mat4 modelCentral = glm::translate(glm::mat4(1.0f), visualPos0 + glm::vec3(0, 5.0f, 0));
    glUniform1i(glGetUniformLocation(colorShader->program, "u_is_central_station"), 1);
    glUniform1f(glGetUniformLocation(colorShader->program, "u_time_factor"), timerFactor);
    RenderMesh(meshes[MeshNames.at(MeshType::CUBE_CENTRAL_STATION)], colorShader, modelCentral);

	// stop rendering effect for resource stations
    glUniform1i(glGetUniformLocation(colorShader->program, "u_is_central_station"), 0);

	// render the rest of stations with size based on resource availability
    float collS = 0.5f, normS = 1.0f;
    float s1 = gameStations[1]->hasResource ? normS : collS;
    RenderMesh(meshes[MeshNames.at(MeshType::CUBE_STATION)], colorShader, glm::scale(glm::translate(glm::mat4(1.0f), visualPos1 + glm::vec3(0, 5.0f * s1, 0)), glm::vec3(s1)));

    float s2 = gameStations[2]->hasResource ? normS : collS;
    RenderMesh(meshes[MeshNames.at(MeshType::SPHERE_STATION)], colorShader, glm::scale(glm::translate(glm::mat4(1.0f), visualPos2 + glm::vec3(0, 5.0f * s2, 0)), glm::vec3(s2)));

    float s3 = gameStations[3]->hasResource ? normS : collS;
    RenderMesh(meshes[MeshNames.at(MeshType::PYRAMID_STATION)], colorShader, glm::scale(glm::translate(glm::mat4(1.0f), visualPos3 + glm::vec3(0, 5.0f * s3, 0)), glm::vec3(s3)));

	// ground platform render
    RenderMesh(meshes[MeshNames.at(MeshType::GROUND_PLATFORM)], colorShader, glm::translate(glm::mat4(1), glm::vec3(0, -0.1f, 0)));
    
	// body of water render
    RenderMesh(meshes[MeshNames.at(MeshType::RIVER_WEST_SECTION_1)], colorShader, glm::translate(glm::mat4(1), glm::vec3(0, 0.01f, 0)));
    RenderMesh(meshes[MeshNames.at(MeshType::RIVER_WEST_SECTION_2)], colorShader, glm::rotate(glm::translate(glm::mat4(1), glm::vec3(-3 * l, 0.2, 1.5 * l)), RADIANS(135), glm::vec3(0, 1, 0)) * glm::translate(glm::mat4(1), glm::vec3(3 * l, 0.2, -1.5 * l)));
    RenderMesh(meshes[MeshNames.at(MeshType::RIVER_WEST_SECTION_3)], colorShader, glm::rotate(glm::translate(glm::mat4(1), glm::vec3(-2.4 * l, 0.2, 3 * l)), RADIANS(90), glm::vec3(0, 1, 0)) * glm::translate(glm::mat4(1), glm::vec3(2.4 * l, 0.2, -3 * l)));
    RenderMesh(meshes[MeshNames.at(MeshType::RIVER_WEST_SECTION_4)], colorShader, glm::rotate(glm::translate(glm::mat4(1), glm::vec3(-1.5 * l, 0.2, 4.8 * l)), RADIANS(135), glm::vec3(0, 1, 0)) * glm::translate(glm::mat4(1), glm::vec3(1.5 * l, 0.2, -4.8 * l)));
    RenderMesh(meshes[MeshNames.at(MeshType::RIVER_WEST_SECTION_5)], colorShader, glm::rotate(glm::translate(glm::mat4(1), glm::vec3(-0.6 * l, 0.2, 8 * l)), RADIANS(90), glm::vec3(0, 1, 0)) * glm::translate(glm::mat4(1), glm::vec3(0.6 * l, 0.2, -8 * l)));
    RenderMesh(meshes[MeshNames.at(MeshType::RIVER_WEST_SECTION_6)], colorShader, glm::rotate(glm::translate(glm::mat4(1), glm::vec3(-3.5 * l, 0.2, -0.5 * l)), RADIANS(45), glm::vec3(0, 1, 0)) * glm::translate(glm::mat4(1), glm::vec3(3.5 * l, 0.2, 0.5 * l)));
    RenderMesh(meshes[MeshNames.at(MeshType::RIVER_WEST_SECTION_7)], colorShader, glm::rotate(glm::translate(glm::mat4(1), glm::vec3(-3.5 * l, 0.2, -2.5 * l)), RADIANS(135), glm::vec3(0, 1, 0)) * glm::translate(glm::mat4(1), glm::vec3(3.5 * l, 0.2, 2.5 * l)));
    RenderMesh(meshes[MeshNames.at(MeshType::RIVER_WEST_SECTION_8)], colorShader, glm::rotate(glm::translate(glm::mat4(1), glm::vec3(-4.5 * l, 0.2, -5 * l)), RADIANS(90), glm::vec3(0, 1, 0)) * glm::translate(glm::mat4(1), glm::vec3(4.5 * l, 0.2, 5 * l)));
    RenderMesh(meshes[MeshNames.at(MeshType::RIVER_EAST_SECTION_1)], colorShader, glm::rotate(glm::translate(glm::mat4(1), glm::vec3(3.5 * l, 0.2, 3 * l)), RADIANS(90), glm::vec3(0, 1, 0)) * glm::translate(glm::mat4(1), glm::vec3(-3.5 * l, 0.2, -3 * l)));
    RenderMesh(meshes[MeshNames.at(MeshType::RIVER_EAST_SECTION_2)], colorShader, glm::rotate(glm::translate(glm::mat4(1), glm::vec3(4.5 * l, 0.2, -5 * l)), RADIANS(45), glm::vec3(0, 1, 0)) * glm::translate(glm::mat4(1), glm::vec3(-4.5 * l, 0.2, 5 * l)));
    
	// mountain render
    RenderMesh(meshes[MeshNames.at(MeshType::MOUNTAIN)], colorShader, glm::translate(glm::mat4(1.0f), glm::vec3(0, 0.5f, 0)));

	// lake render
    RenderMesh(meshes[MeshNames.at(MeshType::LAKE)], colorShader, glm::translate(glm::mat4(1), glm::vec3(0, 0.01f, 0)));
    
	// if order complete, render finish line
    if (renderFinishLine) RenderMesh(meshes[MeshNames.at(MeshType::FINISH_CIRCLE)], colorShader, glm::translate(glm::mat4(1), glm::vec3(-4 * l, 0.2f, 6 * l)));

	// render tracks
    for (Rail* rail : tracks) {
        glm::vec3 diff = rail->p2 - rail->p1;
        glm::mat4 mm = glm::scale(glm::rotate(glm::translate(glm::mat4(1), (rail->p1 + rail->p2) * 0.5f + glm::vec3(0, rail->height * 0.5f, 0)), atan2(diff.x, diff.z) - 1.5708f, glm::vec3(0, 1, 0)), glm::vec3(glm::length(diff), rail->height, 1.0f));
        RenderMesh(meshes[MeshNames.at(rail->meshType)], colorShader, mm);
    }

    // render the hud orders
    for (size_t i = 0; i < currentCommand.size(); i++) {
        glm::mat4 mm = glm::translate(glm::mat4(1), glm::vec3(1 * l + (i * 10.0f), 20.0f, 6 * l + 15.0f));
        mm = glm::scale(mm, glm::vec3(4.0f));

        MeshType om = (currentCommand[i] == MeshType::CUBE_STATION_COLLIDER) ? MeshType::CUBE_ORDER :
            (currentCommand[i] == MeshType::SPHERE_STATION_COLLIDER ? MeshType::SPHERE_ORDER : MeshType::PYRAMID_ORDER);
        RenderMesh(meshes[MeshNames.at(om)], colorShader, mm);
    }

    // time left text renderer
    string timerStr = "TIME LEFT: " + to_string((int)gameTimer) + "s";
    glm::vec3 tColor = (gameTimer < 10.0f) ? glm::vec3(1, 0, 0) : glm::vec3(0, 0, 1);
    textRenderer->RenderText(timerStr, 20.0f, 20.0f, 1.0f, tColor);

    if (gameOver) {
        RenderGameOverScreen();
    }
}

void CargoDeliveryGameController::RenderMesh(Mesh* mesh, Shader* shader, const glm::mat4& modelMatrix) {
    if (!mesh || !shader || !shader->program) return;
    shader->Use();
    glUniformMatrix4fv(shader->loc_view_matrix, 1, GL_FALSE, glm::value_ptr(camera->GetViewMatrix()));
    glUniformMatrix4fv(shader->loc_projection_matrix, 1, GL_FALSE, glm::value_ptr(projectionMatrix));
    glUniformMatrix4fv(shader->loc_model_matrix, 1, GL_FALSE, glm::value_ptr(modelMatrix));
    mesh->Render();
}

void CargoDeliveryGameController::OnInputUpdate(float deltaTime, int mods) {
    if (window->MouseHold(GLFW_MOUSE_BUTTON_RIGHT)) {
        float speed = 100.0f;
        if (window->KeyHold(GLFW_KEY_W)) camera->TranslateForward(speed * deltaTime);
        if (window->KeyHold(GLFW_KEY_S)) camera->TranslateForward(-speed * deltaTime);
        if (window->KeyHold(GLFW_KEY_A)) camera->TranslateRight(-speed * deltaTime);
        if (window->KeyHold(GLFW_KEY_D)) camera->TranslateRight(speed * deltaTime);

		if (window->KeyHold(GLFW_KEY_E)) camera->TranslateUpward(speed * deltaTime);
		if (window->KeyHold(GLFW_KEY_Q)) camera->TranslateUpward(-speed * deltaTime);
    }
    else if (!gameOver) {
        trainInput = glm::vec3(0);
        if (window->KeyHold(GLFW_KEY_W)) trainInput.z -= 1.0f;
        if (window->KeyHold(GLFW_KEY_S)) trainInput.z += 1.0f;
        if (window->KeyHold(GLFW_KEY_A)) trainInput.x -= 1.0f;
        if (window->KeyHold(GLFW_KEY_D)) trainInput.x += 1.0f;

        if (window->KeyHold(GLFW_KEY_Q)) { trainInput.x -= 1.0f; trainInput.z -= 1.0f; }
        if (window->KeyHold(GLFW_KEY_E)) { trainInput.x += 1.0f; trainInput.z -= 1.0f; }
        if (window->KeyHold(GLFW_KEY_Z)) { trainInput.x -= 1.0f; trainInput.z += 1.0f; }
        if (window->KeyHold(GLFW_KEY_C)) { trainInput.x += 1.0f; trainInput.z += 1.0f; }
        if (glm::length(trainInput) > 0) { trainInput = glm::normalize(trainInput); gameStarted = true; }
    }
}
void CargoDeliveryGameController::OnKeyPress(int key, int mods) {
	// when R pressed, reset the game and stats
    if (key == GLFW_KEY_R && myTrain && startRail) {
        myTrain->Reset(startRail); gameTimer = 60.0f; gameOver = false; gameStarted = false; renderFinishLine = false;
        GenerateNewCommand(); for (Station* s : gameStations) s->hasResource = true;

        numberOfOrdersCompleted = 0;
        totalNumberOfShapesCollected = 0;
        numberOfShapesMissedOnLastOrder = 0;
        numberOfRailsTraversed = 0;
    }
}
void CargoDeliveryGameController::OnMouseMove(int mouseX, int mouseY, int deltaX, int deltaY) {
    if (window->MouseHold(GLFW_MOUSE_BUTTON_RIGHT)) { camera->RotateFirstPerson_OX(-deltaY * 0.001f); camera->RotateFirstPerson_OY(-deltaX * 0.001f); }
}
void CargoDeliveryGameController::OnKeyRelease(int key, int mods) {}
void CargoDeliveryGameController::OnMouseBtnPress(int mouseX, int mouseY, int button, int mods) {}
void CargoDeliveryGameController::OnMouseBtnRelease(int mouseX, int mouseY, int button, int mods) {}
void CargoDeliveryGameController::OnMouseScroll(int mouseX, int mouseY, int offsetX, int offsetY) {}
void CargoDeliveryGameController::OnWindowResize(int width, int height) {}