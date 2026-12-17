#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstddef>
#include <optional>
#include <string>

namespace oor::model
{

// One HeatFluxNodeSetLoad card: a uniform heat flux into a set of grid points.
//
// Record: HeatFluxNodeSetLoad;id;faceKind;heatFlux;area;node1;node2;node3;node4;node5;node6;node7;node8
// faceKind is the type of face: Point (1 grid point), Line or ReversedNormal (2), AreaTria3 (3), AreaQuad4 (4),
// AreaTria6 (4 to 6) or AreaQuad8 (5 to 8). area, the area factor, may be blank. The grid points need not belong to a
// surface element; `nodes` has them, 0 where a point is absent.
struct HeatFluxNodeSetLoadCard
{
    static constexpr std::size_t NODE_COUNT = 8;

    base::EntityId id = 0;
    std::string faceKind = "AreaQuad4";
    double heatFlux = 0.0;
    std::optional<double> area;
    std::array<base::EntityId, NODE_COUNT> nodes = {};
};

} // namespace oor::model
