#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/thermal/ThermalRuns.hpp"

#include <vector>

namespace oor::model
{

// One HeatFluxUniformLoad card: a uniform heat flux into surface elements.
//
// Record: HeatFluxUniformLoad;id;heatFlux;<elements: elemId>
// or: ... elemId1 "Through" elemId2. The elements are HeatSurfaceSide, HeatSurfaceNodes and HeatSurfacePointOrLine
// elements; an ID is not zero, and a negative ID is the back face of the surface element.
struct HeatFluxUniformLoadCard
{
    base::EntityId id = 0;
    double heatFlux = 0.0;
    std::vector<ThermalRun> elements;
};

} // namespace oor::model
