#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstdint>

namespace oor::model
{

// One AeroStripPanel card: an aerodynamic macro element for strip theory, a panel cut into strips that span the whole
// chord.
//
// Record: AeroStripPanel;id;propId;positionFrameId;spanBoxCount;spanDivisionListId;xCoord1;yCoord1;zCoord1;rootChord;
//     xCoord4;yCoord4;zCoord4;tipChord
// The planform is the trapezoid of AeroLiftingPanel: point 1 (xCoord1, yCoord1, zCoord1) and point 4 (xCoord4, yCoord4,
// zCoord4) are the ends of the leading edge, in the coordinate system positionFrameId (0 is the basic system); point 2
// is rootChord behind point 1 and point 3 tipChord behind point 4, along the x axis of the aerodynamic coordinate
// system. A chord that is 0.0 makes a triangle; the two are never both 0.0. propId names an AeroStripProp (the strip
// properties).
//
// The strips are spanBoxCount equal divisions of the span when spanBoxCount is positive, else the division points of
// the AeroFactorList spanDivisionListId (fractions of the span, one more than the strips). spanDivisionListId is used
// only when spanBoxCount is zero, and the card keeps both when a deck gives both, as AeroLiftingPanel does. The strips
// are numbered from id on (they must not clash with the grid, scalar and extra points; a rule between cards that is not
// checked here), so the card owns one ID a strip (the ReferenceTarget::AeroBox of a spline).
//
// Fields 6 to 8 are blank cells of the layout: a value there, or after tipChord, is refused.
struct AeroStripPanelCard
{
    base::EntityId id = 0;
    base::EntityId propId = 0;
    base::EntityId positionFrameId = 0;
    std::int32_t spanBoxCount = 0;
    base::EntityId spanDivisionListId = 0;
    std::array<double, 3> point1 =
        {}; // xCoord1, yCoord1, zCoord1: the inboard end of the leading edge, in positionFrameId
    double rootChord = 0.0;
    std::array<double, 3> point4 =
        {}; // xCoord4, yCoord4, zCoord4: the outboard end of the leading edge, in positionFrameId
    double tipChord = 0.0;
};

} // namespace oor::model
