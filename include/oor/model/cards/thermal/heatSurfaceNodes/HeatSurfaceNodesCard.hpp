#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstddef>
#include <string>

namespace oor::model
{

// One HeatSurfaceNodes card: a boundary condition surface element defined by its grid points.
//
// Record: HeatSurfaceNodes;id;kind;frontViewId;backViewId;frontRadiationPropId;backRadiationPropId;node1;node2;node3;
//     node4;node5;node6;node7;node8
// kind is ReversedNormal or ReversedNormal1 (the edge of an axisymmetric element: two primary points and an optional
// mid-side point node3), AreaTria3 (node1 to node3), AreaQuad4 (node1 to node4), AreaTria6 (the three corners node1 to
// node3 and up to three mid-side points) or AreaQuad8 (the four corners node1 to node4 and up to four mid-side points).
// A blank kind (empty) takes the kind of the HeatSurfaceDefaults when the deck is read
// (HeatSurfaceNodesTable::finishRead), and so does a blank ViewFactorFace or RadiationProp number (0). The grid points
// are `nodes`, 0 where a point is absent.
struct HeatSurfaceNodesCard
{
    static constexpr std::size_t NODE_COUNT = 8;

    base::EntityId id = 0;
    std::string kind = "AreaQuad4";
    base::EntityId frontViewId = 0;
    base::EntityId backViewId = 0;
    base::EntityId frontRadiationPropId = 0;
    base::EntityId backRadiationPropId = 0;
    std::array<base::EntityId, NODE_COUNT> nodes = {};
};

} // namespace oor::model
