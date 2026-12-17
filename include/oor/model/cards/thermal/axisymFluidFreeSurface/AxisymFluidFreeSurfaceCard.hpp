#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <optional>
#include <vector>

namespace oor::model
{

// A point of the lists of the axisymmetric fluid (AxisymFluidFreeSurface, AxisymFluidBoundaryList): the ID of an
// AxisymFluidRing, or one of the two words that say the list meets the polar axis: Axis (at its first point) and
// LocalAxis (at its last one).
inline constexpr base::EntityId AXIS_POINT = -1;
inline constexpr base::EntityId LAST_AXIS_POINT = -2;

// One AxisymFluidFreeSurface card: the fluid points (AxisymFluidRing) of a free surface boundary of an axisymmetric
// fluid model.
//
// Record: AxisymFluidFreeSurface;density;<fluidPoints: fluidPointId>
// density is the mass density at the surface (blank: defaultDensity of the AxisymFluidControl card). The points are
// AxisymFluidRing IDs, in the order of travel with the fluid on the right; the first may be the word Axis (stored as
// AXIS_POINT) and the last LocalAxis (LAST_AXIS_POINT). The AxisymFluidRing card is not typed, so the IDs are not
// references.
struct AxisymFluidFreeSurfaceCard
{
    std::optional<double> density;
    std::vector<base::EntityId> points;
};

} // namespace oor::model
