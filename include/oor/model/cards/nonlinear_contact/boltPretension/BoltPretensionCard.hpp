#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstdint>
#include <string>
#include <vector>

namespace oor::model
{

// One BoltPretension card: a pre-tension bolt model of SOL 400 with advanced nonlinear elements, loaded at a layer of
// elements along a cross-section of the bolt, with no need to duplicate grid points: forces or displacements applied at
// the control grid point controlNode (its first degree of freedom, along the bolt axis) pretension the bolt.
//
// Record: BoltPretension;id;controlNode;form;directionX;directionY;directionZ;offset;idType;<keyed sections>
//   Elems;<elements: element>
//   Nodes;<nodes: node>
// form 0 (the default) gives the elements of the bolt and finds the axis and the cross-section itself (offset moves the
// cross-section along the axis, as a fraction of the bolt length); form 1 gives the axis (directionX to directionZ),
// the grid points of the cross-section (nodes) and the elements that share them and lie on the opposite side of the
// axis (elements). With idType Set the lists are the ID of one TypedIdList each, of type elements and nodes.
struct BoltPretensionCard
{
    base::EntityId id = 0;                // the ID of the bolt
    base::EntityId controlNode = 0;       // the control grid point
    std::int32_t form = 0;                // 0 or 1
    std::array<double, 3> axis{};         // directionX to directionZ: the direction of the axis (form 1)
    double offset = 0.0;                  // the position of the cross-section for form 0
    std::string idType = "List";          // List or Set
    std::vector<base::EntityId> elements; // elements: element IDs, or one TypedIdList ID
    std::vector<base::EntityId> nodes;    // nodes: grid point IDs, or one TypedIdList ID
};

} // namespace oor::model
