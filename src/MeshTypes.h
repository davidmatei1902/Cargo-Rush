#pragma once
#include <string>
#include <map>

namespace m1 {

    enum class MeshType {
		// Generic
        CUBE,
        CYLINDER,
        GROUND_PLATFORM,

        // Train Specifics
        TRAIN_WHEEL,    // Red Cylinder
        TRAIN_CHASSIS,  // The "Yellow Thing"
        LOCO_CABIN,     // Green Box
        LOCO_ENGINE,    // Blue Cylinder
		LOCO_NOSE,      // Purple Cylinder for nose
        WAGON_BODY,     // Green Box

		// Rail Specifics
        RAIL_GROUND,
        RAIL_BRIDGE,
        RAIL_TUNNEL,

		// Station Scenery
        CUBE_CENTRAL_STATION,

        CUBE_STATION,
		SPHERE_STATION,
		PYRAMID_STATION,

		// Station Colliders
        CUBE_CENTRAL_STATION_COLLIDER,
        CUBE_STATION_COLLIDER,
        SPHERE_STATION_COLLIDER,
        PYRAMID_STATION_COLLIDER,

        // Finish Circle
        FINISH_CIRCLE,

        // Game Lost Overlay
        GAME_LOST_SCREEN_OVERLAY,

		// Order Specifics
		CUBE_ORDER,
		SPHERE_ORDER,
		PYRAMID_ORDER,

        // Scenery
        RIVER_WEST_SECTION_1,
        RIVER_WEST_SECTION_2,
        RIVER_WEST_SECTION_3,
        RIVER_WEST_SECTION_4,
        RIVER_WEST_SECTION_5,
        RIVER_WEST_SECTION_6,
        RIVER_WEST_SECTION_7,
        RIVER_WEST_SECTION_8,

        RIVER_EAST_SECTION_1,
        RIVER_EAST_SECTION_2,

        LAKE,

        MOUNTAIN
    };

    inline std::string MeshTypeToString(MeshType type) {
        switch (type) {
        case MeshType::CUBE:             return "myCube";
        case MeshType::CYLINDER:         return "cylinder";
        case MeshType::GROUND_PLATFORM:  return "groundPlatform";
        case MeshType::TRAIN_WHEEL:      return "train_wheel";
        case MeshType::TRAIN_CHASSIS:    return "train_chassis";
        case MeshType::LOCO_CABIN:       return "loco_cabin";
        case MeshType::LOCO_ENGINE:      return "loco_engine";
		case MeshType::LOCO_NOSE:        return "loco_nose";
        case MeshType::WAGON_BODY:       return "wagon_body";

        case MeshType::RAIL_GROUND:      return "rail_ground";
        case MeshType::RAIL_BRIDGE:      return "rail_bridge";
        case MeshType::RAIL_TUNNEL:      return "rail_tunnel";

		case MeshType::CUBE_CENTRAL_STATION: return "cube_central_station";
		case MeshType::CUBE_STATION:    return "cube_station";
		case MeshType::SPHERE_STATION:  return "sphere_station";
		case MeshType::PYRAMID_STATION: return "pyramid_station";

        case MeshType::CUBE_CENTRAL_STATION_COLLIDER: return "central_station_collider";
        case MeshType::CUBE_STATION_COLLIDER: return "cube_station_collider";
        case MeshType::SPHERE_STATION_COLLIDER: return "sphere_station_collider";
        case MeshType::PYRAMID_STATION_COLLIDER: return "pyramid_station_collider";

		case MeshType::FINISH_CIRCLE:        return "finish_circle";

		case MeshType::GAME_LOST_SCREEN_OVERLAY:       return "screen_overlay";

		case MeshType::CUBE_ORDER:       return "cube_order";
		case MeshType::SPHERE_ORDER:     return "sphere_order";
		case MeshType::PYRAMID_ORDER:    return "pyramid_order";

		case MeshType::RIVER_WEST_SECTION_1: return "west_river_section_1";
        case MeshType::RIVER_WEST_SECTION_2: return "west_river_section_2";
        case MeshType::RIVER_WEST_SECTION_3: return "west_river_section_3";
        case MeshType::RIVER_WEST_SECTION_4: return "west_river_section_4";
        case MeshType::RIVER_WEST_SECTION_5: return "west_river_section_5";
        case MeshType::RIVER_WEST_SECTION_6: return "west_river_section_6";
        case MeshType::RIVER_WEST_SECTION_7: return "west_river_section_7";
        case MeshType::RIVER_WEST_SECTION_8: return "west_river_section_8";

		case MeshType::LAKE:            return "lake";

        case MeshType::RIVER_EAST_SECTION_1: return "east_river_section_1";
        case MeshType::RIVER_EAST_SECTION_2: return "east_river_section_2";

		case MeshType::MOUNTAIN:             return "MOUNTAIN";

        default: return "unknownMesh";
        }
    }

    const static std::map<MeshType, std::string> MeshNames = {
        { MeshType::CUBE,             "myCube" },
        { MeshType::CYLINDER,         "cylinder" },
        { MeshType::GROUND_PLATFORM,  "groundPlatform" },
        { MeshType::TRAIN_WHEEL,      "train_wheel" },
        { MeshType::TRAIN_CHASSIS,    "train_chassis" },
        { MeshType::LOCO_CABIN,       "loco_cabin" },
        { MeshType::LOCO_ENGINE,      "loco_engine" },
		{ MeshType::LOCO_NOSE,        "loco_nose" },
        { MeshType::WAGON_BODY,       "wagon_body" },

        { MeshType::RAIL_GROUND,      "rail_ground" },
        { MeshType::RAIL_BRIDGE,      "rail_bridge" },
        { MeshType::RAIL_TUNNEL,      "rail_tunnel"},

		{ MeshType::CUBE_CENTRAL_STATION , "cube_central_station" },
		{ MeshType::CUBE_STATION ,    "cube_station" },
		{ MeshType::SPHERE_STATION ,  "sphere_station" },
		{ MeshType::PYRAMID_STATION , "pyramid_station" },

        { MeshType::CUBE_CENTRAL_STATION_COLLIDER, "central_station_collider" },
        { MeshType::CUBE_STATION_COLLIDER, "cube_station_collider" },
        { MeshType::SPHERE_STATION_COLLIDER, "sphere_station_collider" },
        { MeshType::PYRAMID_STATION_COLLIDER, "pyramid_station_collider" },

		{ MeshType::FINISH_CIRCLE,        "finish_circle" },

		{ MeshType::GAME_LOST_SCREEN_OVERLAY,       "screen_overlay" },

        { MeshType::CUBE_ORDER,       "cube_order" },
        { MeshType::SPHERE_ORDER,     "sphere_order" },
		{ MeshType::PYRAMID_ORDER,    "pyramid_order" },

        { MeshType::RIVER_WEST_SECTION_1, "west_river_section_1"},
        { MeshType::RIVER_WEST_SECTION_2, "west_river_section_2"},
        { MeshType::RIVER_WEST_SECTION_3, "west_river_section_3"},
        { MeshType::RIVER_WEST_SECTION_4, "west_river_section_4"},
        { MeshType::RIVER_WEST_SECTION_5, "west_river_section_5"},
        { MeshType::RIVER_WEST_SECTION_6, "west_river_section_6"},
        { MeshType::RIVER_WEST_SECTION_7, "west_river_section_7"},
        { MeshType::RIVER_WEST_SECTION_8, "west_river_section_8"},

		{ MeshType::LAKE,             "lake" },

        { MeshType::RIVER_EAST_SECTION_1, "east_river_section_1"},
        { MeshType::RIVER_EAST_SECTION_2, "east_river_section_2"},
		{ MeshType::MOUNTAIN,             "MOUNTAIN" }

    };
}