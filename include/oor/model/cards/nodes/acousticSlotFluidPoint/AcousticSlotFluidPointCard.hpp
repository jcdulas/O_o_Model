#pragma once

#include "oor/base/ids/EntityId.hpp"

namespace oor::model
{

// One AcousticSlotFluidPoint card: an axisymmetric fluid point of the acoustic cavity (slot) analysis, a scalar degree
// of freedom (the pressure) with a two-dimensional location. The card needs an AcousticSlotControl card in the deck,
// which is a rule between cards.
//
// Record: AcousticSlotFluidPoint;id;radius;zCoord
//
// The ID is a number below 1000000 in the node ID space (unique with respect to the scalar, structural, fluid and extra
// points). radius is the radial location in the basic system (above zero) and zCoord the axial one. For plotting the
// radius location is the basic X coordinate and the zCoord location the basic Y coordinate (a geometry rule that is not
// the card's). The grid points on the slot boundaries are AcousticSlotSurfacePoint cards, not AcousticSlotFluidPoint.
struct AcousticSlotFluidPointCard
{
    base::EntityId id = 0;
    double radius = 0.0;
    double zCoord = 0.0;
};

} // namespace oor::model
