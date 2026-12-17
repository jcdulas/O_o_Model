#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <optional>

namespace oor::model
{

// One AcousticSlotSurfacePoint card: a slot surface point of the acoustic cavity (slot) analysis, a scalar degree of
// freedom (the pressure) with a two-dimensional location and a slot width. The card needs an AcousticSlotControl card
// in the deck, which is a rule between cards. The AcousticSlot3 and AcousticSlot4 elements and the AcousticSlotBoundary
// boundary list name these points.
//
// Record: AcousticSlotSurfacePoint;id;radius;zCoord;slotWidth;fluidPointId
//
// The ID is in the node ID space. radius is the radial location in the basic system and may be any real but zero;
// zCoord the axial one. For plotting radius is the basic X coordinate, zCoord the basic Y coordinate and the slot width
// slotWidth the basic zCoord coordinate (the pressure is plotted in the basic zCoord direction): the geometry of a slot
// element follows that rule, which is not the card's. slotWidth is the slot width or thickness, zero or more, and when
// it is blank the AcousticSlotControl default defaultSlotWidth applies, which only the model can tell, so a blank
// slotWidth is kept blank (an empty optional, a NaN in the column) and not a default.
//
// fluidPointId is blank (0 here) or the number of an AcousticSlotFluidPoint fluid point: it is given only when the
// point is on an interface with the central cavity, and the AcousticAxisymFluid2 to AcousticAxisymFluid4 elements next
// to it name it. The format asks the fluidPointId to be defined on an AcousticSlotFluidPoint card too: a node
// reference. When fluidPointId is given, radius must be above zero.
struct AcousticSlotSurfacePointCard
{
    base::EntityId id = 0;
    double radius = 0.0;
    double zCoord = 0.0;
    std::optional<double> slotWidth; // blank: the defaultSlotWidth of the AcousticSlotControl
    base::EntityId fluidPointId = 0; // blank: not on an interface
};

} // namespace oor::model
