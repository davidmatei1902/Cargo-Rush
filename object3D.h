#pragma once

#include <string>
#include "core/gpu/mesh.h"
#include "utils/glm_utils.h"

namespace object3D
{
	// primitive meshes
    Mesh* CreateCube(const std::string& name, glm::vec3 center, float size, glm::vec3 color, bool fill = true);
    Mesh* CreateCylinder(const std::string& name, glm::vec3 center, float radius, float height, int slices, glm::vec3 color, bool fill = true);
    Mesh* CreateRail(const std::string& name, glm::vec3 start, float length, float width, glm::vec3 color, bool fill = true);
	Mesh* CreateRectangle(const std::string& name, glm::vec3 center, float length, float width, float height, glm::vec3 color, bool fill = true);
	Mesh* CreateSphere(const std::string& name, glm::vec3 center, float radius, int sectors, int stacks, glm::vec3 color, bool fill = true);
	Mesh* CreatePyramid(const std::string& name, glm::vec3 center, float baseLength, float height, glm::vec3 color, bool fill = true);

	// special meshes
    Mesh* CreateTrack(const std::string& name, glm::vec3 center, float length, float width, float height, glm::vec3 color);
}
