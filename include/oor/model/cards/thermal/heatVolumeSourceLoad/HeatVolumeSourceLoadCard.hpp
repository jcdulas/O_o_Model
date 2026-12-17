#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/thermal/ThermalRuns.hpp"

#include <vector>

namespace oor::model
{

// One HeatVolumeSourceLoad card: the volumetric heat generated in a list of conduction elements.
//
// Record: HeatVolumeSourceLoad;id;heatGeneration;controlNode;<elements: elemId>
// or with ranges: ... elemId1 "Through" elemId2 "By" increment. id is a load set, heatGeneration the power per unit
// volume (the heat generation capability heatGenerationFactor of the HeatIsoMat or HeatAnisoMat multiplies it),
// controlNode the control point whose temperature is a multiplier (0 when blank). The elements are conduction elements,
// as written: single IDs and ranges.
struct HeatVolumeSourceLoadCard
{
    base::EntityId id = 0;
    double heatGeneration = 0.0;
    base::EntityId controlNode = 0;
    std::vector<ThermalRun> elements;
};

} // namespace oor::model
