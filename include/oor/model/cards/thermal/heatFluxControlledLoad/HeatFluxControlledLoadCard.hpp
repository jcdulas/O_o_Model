#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/thermal/ThermalRuns.hpp"

#include <vector>

namespace oor::model
{

// One HeatFluxControlledLoad card: a uniform heat flux (or its multiplier) into a boundary surface.
//
// Record: HeatFluxControlledLoad;id;heatFlux;controlNode;<elements: elemId>
// or with ranges: ... elemId1 "Through" elemId2 "By" increment. heatFlux is the heat flux into the surface, controlNode
// the control point whose temperature multiplies it (0 when blank). The elements are HeatSurfaceSide, HeatSurfaceNodes
// and HeatSurfacePointOrLine elements: single IDs, which are not zero (a negative one is the back face), and ranges.
struct HeatFluxControlledLoadCard
{
    base::EntityId id = 0;
    double heatFlux = 0.0;
    base::EntityId controlNode = 0;
    std::vector<ThermalRun> elements;
};

} // namespace oor::model
