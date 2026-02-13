#include "Rail.h"

Rail::Rail(glm::vec3 start, glm::vec3 end, m1::MeshType type)
    : p1(start), p2(end), meshType(type)
{
	// height based on mesh type
    switch (meshType) {
        case m1::MeshType::RAIL_BRIDGE: height = 0.5f; break;
        case m1::MeshType::RAIL_TUNNEL: height = 0.5f; break;
	    case m1::MeshType::RAIL_GROUND: height = 0.5f; break;
    default: height = 0.1f; break;
    }
}

void Rail::Connect(Rail* other, bool oneWay) {
    if (!other || other == this) return;

    // check if the rail is already in our neighbor list
    for (auto* r : neighbors) {
        if (r == other) return;
    }

    // we connect to the other rail (r0 -> r1)
    this->neighbors.push_back(other);

    // the other rail connects back to us ONLY if it is NOT oneWay
    if (!oneWay) {
        // check if we are already connected to avoid duplicates
        bool alreadyConnected = false;
        for (auto* r : other->neighbors) {
            if (r == this) {
                alreadyConnected = true;
                break;
            }
        }

        if (!alreadyConnected) {
            other->neighbors.push_back(this);
        }
    }
}