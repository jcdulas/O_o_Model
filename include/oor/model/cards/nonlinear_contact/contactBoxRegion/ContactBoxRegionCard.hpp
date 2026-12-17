#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstdint>

namespace oor::model
{

// One ContactBoxRegion card: a 3D contact region of SOL 700 made of the elements inside a box (hexahedron-like region);
// the surfaceId of a ContactBody names it. The corners are given by eight grid points (form 1) or by eight points of
// the basic system (form 2, Coordinates in field 2).
//
// Record: ContactBoxRegion;id;inclusionRule;coordinateForm;cornerNode1;cornerNode2;cornerX1;cornerNode3;cornerY1;
//     cornerNode4;cornerZ1;cornerNode5;cornerX2;cornerNode6;cornerY2;cornerNode7;cornerZ2;cornerNode8;cornerX3;
//     cornerY3;cornerZ3;cornerX4;cornerY4;cornerZ4;cornerX5;cornerY5;cornerZ5;cornerX6;cornerY6;cornerZ6;cornerX7;
//     cornerY7;cornerZ7;cornerX8;cornerY8;cornerZ8
// The corners are numbered like the grid points of a SolidHexa.
struct ContactBoxRegionCard
{
    // unique among ContactElemSurface, ContactBoxRegion, ContactPropertyRegion and ContactMaterialRegion
    base::EntityId id = 0;
    std::int32_t inclusionRule = 0; // 0: an element with one grid point in the box is in it; 1: all its points must be
    bool byCoordinates = false;     // form 2: the corners are points, not grid points
    std::array<base::EntityId, 8> cornerNodes{}; // form 1: cornerNode1 to cornerNode8
    std::array<double, 24> cornerCoordinates{};  // form 2: cornerX1, cornerY1, cornerZ1, cornerX2, ... cornerZ8
};

} // namespace oor::model
