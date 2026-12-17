#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/thermal/axisymFluidFreeSurface/AxisymFluidFreeSurfaceCard.hpp"

#include <optional>
#include <vector>

namespace oor::model
{

// One AxisymFluidBoundaryList card: the fluid points (AxisymFluidRing) of the boundary between an axisymmetric fluid
// and a structure.
//
// Record: AxisymFluidBoundaryList;density;<fluidPoints: fluidPointId>
// density is the fluid mass density at the boundary (blank: defaultDensity of the AxisymFluidControl card; 0.0
// generates no boundary matrix terms). The points are AxisymFluidRing IDs, in the order of travel with the fluid on the
// right; the first may be the word Axis (AXIS_POINT, of AxisymFluidFreeSurfaceCard.hpp) and the last LocalAxis
// (LAST_AXIS_POINT). The AxisymFluidRing card is not typed, so the IDs are not references.
struct AxisymFluidBoundaryListCard
{
    std::optional<double> density;
    std::vector<base::EntityId> points;
};

} // namespace oor::model
