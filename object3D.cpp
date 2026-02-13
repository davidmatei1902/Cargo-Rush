#include "object3D.h"
#include <vector>
#include <cmath>
#include "core/engine.h"
#include "utils/gl_utils.h"

#include "MeshTypes.h"  

using namespace m1;

Mesh* object3D::CreateCube(const std::string& name, glm::vec3 center, float size, glm::vec3 color, bool fill) {
    float half = size / 2.0f;
    std::vector<VertexFormat> vertices = {
        VertexFormat(center + glm::vec3(-half, -half, -half), color),
        VertexFormat(center + glm::vec3(half, -half, -half), color),
        VertexFormat(center + glm::vec3(half, half, -half), color),
        VertexFormat(center + glm::vec3(-half, half, -half), color),
        VertexFormat(center + glm::vec3(-half, -half, half), color),
        VertexFormat(center + glm::vec3(half, -half, half), color),
        VertexFormat(center + glm::vec3(half, half, half), color),
        VertexFormat(center + glm::vec3(-half, half, half), color)
    };

    std::vector<unsigned int> indices = {
        0,1,2, 0,2,3, // back
        4,5,6, 4,6,7, // front
        0,1,5, 0,5,4, // below
        2,3,7, 2,7,6, // up
        1,2,6, 1,6,5, // right
        0,3,7, 0,7,4  // left
    };

    Mesh* cube = new Mesh(name);
    cube->InitFromData(vertices, indices);
    if (!fill) cube->SetDrawMode(GL_LINE_LOOP);
    return cube;
}

Mesh* object3D::CreateRectangle(const std::string& name, glm::vec3 center,
    float length, float width, float height,
    glm::vec3 color, bool fill) {

    float lx = length / 2.0f;
    float ly = height / 2.0f;
    float lz = width / 2.0f;


    // apply colors to vertices based on X position
    // -lx is the BACK (Start), +lx is the FRONT (End)
    std::vector<VertexFormat> vertices = {
        VertexFormat(center + glm::vec3(-lx, -ly, -lz), color), // bottom-back-left
        VertexFormat(center + glm::vec3(lx, -ly, -lz),  color), // bottom-back-right
        VertexFormat(center + glm::vec3(lx, -ly, lz),   color), // bottom-front-right
        VertexFormat(center + glm::vec3(-lx, -ly, lz),  color), // bottom-front-left
        VertexFormat(center + glm::vec3(-lx, ly, -lz),  color), // top-back-left
        VertexFormat(center + glm::vec3(lx, ly, -lz),   color), // top-back-right
        VertexFormat(center + glm::vec3(lx, ly, lz),    color), // top-front-right
        VertexFormat(center + glm::vec3(-lx, ly, lz),   color)  // top-front-left
    };

    std::vector<unsigned int> indices = {
        // bottom
        0, 1, 2, 0, 2, 3,
        // top
        4, 6, 5, 4, 7, 6,
        // back
        0, 5, 1, 0, 4, 5,
        // front
        3, 2, 6, 3, 6, 7,
        // right
        1, 5, 6, 1, 6, 2,
        // left
        0, 3, 7, 0, 7, 4
    };

    Mesh* rect = new Mesh(name);
    rect->InitFromData(vertices, indices);
    if (!fill)
        rect->SetDrawMode(GL_LINE_LOOP);
    return rect;
}

Mesh* object3D::CreateSphere(const std::string& name, glm::vec3 center, float radius, int sectors, int stacks, glm::vec3 color, bool fill) {
    std::vector<VertexFormat> vertices;
    std::vector<unsigned int> indices;
    for (int i = 0; i <= stacks; ++i) {
        float stackAngle = M_PI / 2 - i * M_PI / stacks; // from pi/2 to -pi/2
        float xy = radius * cosf(stackAngle);
        float z = radius * sinf(stackAngle);
        for (int j = 0; j <= sectors; ++j) {
            float sectorAngle = j * 2 * M_PI / sectors; // from 0 to 2pi
            float x = xy * cosf(sectorAngle);
            float y = xy * sinf(sectorAngle);
            vertices.push_back(VertexFormat(center + glm::vec3(x, y, z), color));
        }
    }
    for (int i = 0; i < stacks; ++i) {
        int k1 = i * (sectors + 1);     // beginning of current stack
        int k2 = k1 + sectors + 1;      // beginning of next stack
        for (int j = 0; j < sectors; ++j, ++k1, ++k2) {
            if (i != 0) {
                indices.push_back(k1);
                indices.push_back(k2);
                indices.push_back(k1 + 1);
            }
            if (i != (stacks - 1)) {
                indices.push_back(k1 + 1);
                indices.push_back(k2);
                indices.push_back(k2 + 1);
            }
        }
    }
    Mesh* sphere = new Mesh(name);
    sphere->InitFromData(vertices, indices);
    if (!fill) sphere->SetDrawMode(GL_LINE_LOOP);
    return sphere;
}

Mesh* object3D::CreatePyramid(const std::string& name, glm::vec3 center, float baseLength, float height, glm::vec3 color, bool fill) {
    float halfBase = baseLength / 2.0f;
    std::vector<VertexFormat> vertices = {
        VertexFormat(center + glm::vec3(-halfBase, 0, -halfBase), color), // base - bottom left
        VertexFormat(center + glm::vec3(halfBase, 0, -halfBase), color),  // base - bottom right
        VertexFormat(center + glm::vec3(halfBase, 0, halfBase), color),   // base - top right
        VertexFormat(center + glm::vec3(-halfBase, 0, halfBase), color),  // base - top left
        VertexFormat(center + glm::vec3(0, height, 0), color)             // apex
    };
    std::vector<unsigned int> indices = {
        // base
        0, 1, 2,
        0, 2, 3,
        // sides
        0, 1, 4,
        1, 2, 4,
        2, 3, 4,
        3, 0, 4
    };
    Mesh* pyramid = new Mesh(name);
    pyramid->InitFromData(vertices, indices);
    if (!fill) pyramid->SetDrawMode(GL_LINE_LOOP);
    return pyramid;
}


Mesh* object3D::CreateCylinder(const std::string& name, glm::vec3 center, float radius, float height, int slices, glm::vec3 color, bool fill) {
    std::vector<VertexFormat> vertices;
    std::vector<unsigned int> indices;

    vertices.push_back(VertexFormat(center + glm::vec3(0, height / 2, 0), color)); // top center
    vertices.push_back(VertexFormat(center + glm::vec3(0, -height / 2, 0), color)); // bottom center

    for (int i = 0; i <= slices; i++) {
        float angle = 2 * M_PI * i / slices;
        float x = radius * cos(angle);
        float z = radius * sin(angle);
        vertices.push_back(VertexFormat(center + glm::vec3(x, height / 2, z), color));   // top edge
        vertices.push_back(VertexFormat(center + glm::vec3(x, -height / 2, z), color));  // bottom edge
    }

    for (int i = 0; i < slices; i++) {
        int top = 2 + i * 2;
        int bottom = top + 1;
        int nextTop = top + 2;
        int nextBottom = bottom + 2;

        // lateral
        indices.push_back(top);
        indices.push_back(bottom);
        indices.push_back(nextTop);
        indices.push_back(bottom);
        indices.push_back(nextBottom);
        indices.push_back(nextTop);

        // top
        indices.push_back(0);
        indices.push_back(nextTop);
        indices.push_back(top);

        // bottom
        indices.push_back(1);
        indices.push_back(bottom);
        indices.push_back(nextBottom);
    }

    Mesh* cyl = new Mesh(name);
    cyl->InitFromData(vertices, indices);
    if (!fill) cyl->SetDrawMode(GL_LINE_LOOP);
    return cyl;
}


Mesh* object3D::CreateRail(const std::string& name, glm::vec3 start, float length, float width, glm::vec3 color, bool fill) {
    glm::vec3 corner = start;
    return CreateCube(name, corner + glm::vec3(0, 0, width / 2), length, color, fill);
}

Mesh* object3D::CreateTrack(const std::string& name, glm::vec3 center, float length, float width, float height, glm::vec3 color) {

    std::vector<VertexFormat> vertices;
    std::vector<unsigned int> indices;

    // strings for comparison
    std::string nameBridge = MeshNames.at(MeshType::RAIL_BRIDGE);
    std::string nameTunnel = MeshNames.at(MeshType::RAIL_TUNNEL);

    // CASE 1: BRIDGE - 2 parallel lines
    if (name == nameBridge) {
        // we create 2 rails, each occupying a portion of the total width
        float bridgeWidth = width * 1.3f;
        float beamW = bridgeWidth / 3.0f;

        // Z offsets for the two rails (left and right relative to the center)
        float zOffsets[2] = { -(width - beamW) / 2.0f, (width - beamW) / 2.0f };

        for (int i = 0; i < 2; i++) {
            glm::vec3 currentCenter = center + glm::vec3(0, 0, zOffsets[i]);

            // dimensions for the current rail
            float lx = length / 2.0f;
            float ly = height / 2.0f;
            float lz = beamW / 2.0f;

            unsigned int startIdx = (unsigned int)vertices.size();

            // the 8 vertices for the current rail section
            vertices.push_back(VertexFormat(currentCenter + glm::vec3(-lx, -ly, -lz), color));
            vertices.push_back(VertexFormat(currentCenter + glm::vec3(lx, -ly, -lz), color));
            vertices.push_back(VertexFormat(currentCenter + glm::vec3(lx, -ly, lz), color));
            vertices.push_back(VertexFormat(currentCenter + glm::vec3(-lx, -ly, lz), color));
            vertices.push_back(VertexFormat(currentCenter + glm::vec3(-lx, ly, -lz), color));
            vertices.push_back(VertexFormat(currentCenter + glm::vec3(lx, ly, -lz), color));
            vertices.push_back(VertexFormat(currentCenter + glm::vec3(lx, ly, lz), color));
            vertices.push_back(VertexFormat(currentCenter + glm::vec3(-lx, ly, lz), color));

            // cube indices with offset
            unsigned int cubeIndices[] = {
                0, 1, 2, 0, 2, 3, // bottom
                4, 6, 5, 4, 7, 6, // top
                0, 5, 1, 0, 4, 5, // back
                3, 2, 6, 3, 6, 7, // front
                1, 5, 6, 1, 6, 2, // right
                0, 3, 7, 0, 7, 4  // left
            };
            for (unsigned int idx : cubeIndices) indices.push_back(startIdx + idx);
        }
    }
    // CASE 2: TUNNEL - dashed line effect
    else if (name == nameTunnel) {
        int dashes = 6; // number of segments
        float dashLen = (length / dashes) * 0.6f; // length of one segment (60% full, 40% gap)
        float stepX = length / dashes;

        // start from the left end
        float startX = -length / 2.0f + stepX / 2.0f;

        for (int i = 0; i < dashes; i++) {
            float posX = startX + i * stepX;
            glm::vec3 currentCenter = center + glm::vec3(posX, 0, 0);

            float lx = dashLen / 2.0f;
            float ly = height / 2.0f;
            float lz = width / 2.0f;

            unsigned int startIdx = (unsigned int)vertices.size();

            // define the 8 vertices for the current dash segment
            vertices.push_back(VertexFormat(currentCenter + glm::vec3(-lx, -ly, -lz), color));
            vertices.push_back(VertexFormat(currentCenter + glm::vec3(lx, -ly, -lz), color));
            vertices.push_back(VertexFormat(currentCenter + glm::vec3(lx, -ly, lz), color));
            vertices.push_back(VertexFormat(currentCenter + glm::vec3(-lx, -ly, lz), color));
            vertices.push_back(VertexFormat(currentCenter + glm::vec3(-lx, ly, -lz), color));
            vertices.push_back(VertexFormat(currentCenter + glm::vec3(lx, ly, -lz), color));
            vertices.push_back(VertexFormat(currentCenter + glm::vec3(lx, ly, lz), color));
            vertices.push_back(VertexFormat(currentCenter + glm::vec3(-lx, ly, lz), color));

            unsigned int cubeIndices[] = {
                0, 1, 2, 0, 2, 3, 4, 6, 5, 4, 7, 6, 0, 5, 1, 0, 4, 5,
                3, 2, 6, 3, 6, 7, 1, 5, 6, 1, 6, 2, 0, 3, 7, 0, 7, 4
            };
            for (unsigned int idx : cubeIndices) indices.push_back(startIdx + idx);
        }
    }
    // CASE 3: NORMAL RAIL - simple solid block
    else {
        float lx = length / 2.0f;
        float ly = height / 2.0f;
        float lz = width / 2.0f;

        // standard 8 vertices for a single cube
        vertices.push_back(VertexFormat(center + glm::vec3(-lx, -ly, -lz), color));
        vertices.push_back(VertexFormat(center + glm::vec3(lx, -ly, -lz), color));
        vertices.push_back(VertexFormat(center + glm::vec3(lx, -ly, lz), color));
        vertices.push_back(VertexFormat(center + glm::vec3(-lx, -ly, lz), color));
        vertices.push_back(VertexFormat(center + glm::vec3(-lx, ly, -lz), color));
        vertices.push_back(VertexFormat(center + glm::vec3(lx, ly, -lz), color));
        vertices.push_back(VertexFormat(center + glm::vec3(lx, ly, lz), color));
        vertices.push_back(VertexFormat(center + glm::vec3(-lx, ly, lz), color));

        unsigned int cubeIndices[] = {
            0, 1, 2, 0, 2, 3, 4, 6, 5, 4, 7, 6, 0, 5, 1, 0, 4, 5,
            3, 2, 6, 3, 6, 7, 1, 5, 6, 1, 6, 2, 0, 3, 7, 0, 7, 4
        };
        for (unsigned int idx : cubeIndices) indices.push_back(idx);
    }

    Mesh* track = new Mesh(name);
    track->InitFromData(vertices, indices);
    return track;
}