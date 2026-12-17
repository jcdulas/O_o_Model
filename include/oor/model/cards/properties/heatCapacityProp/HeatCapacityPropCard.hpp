#pragma once

#include "oor/base/ids/EntityId.hpp"

namespace oor::model
{

// One HeatCapacityProp card: the property of a HeatCapacity2 (a heat transfer damper: the mass that multiplies the
// heat capacity of a HeatIsoMat or HeatAnisoMat material).
//
// Record: HeatCapacityProp;id;matId;heatCapacity
struct HeatCapacityPropCard
{
    base::EntityId id = 0;
    base::EntityId matId = 0;
    double heatCapacity = 0.0; // damping multiplier
};

} // namespace oor::model
