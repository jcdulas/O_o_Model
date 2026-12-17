#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstdint>

namespace oor::model
{

// One AeroLiftingPanel card: an aerodynamic macro element (a panel of boxes of the Doublet-Lattice method or of the
// supersonic lifting-surface theory) given by two leading edge points and the chords at them.
//
// Record: AeroLiftingPanel;id;propId;positionFrameId;spanBoxCount;chordBoxCount;spanDivisionListId;
//     chordDivisionListId;interferenceGroupId;xCoord1;yCoord1;zCoord1;rootChord;xCoord4;yCoord4;zCoord4;tipChord
// The panel is the trapezoid 1-2-3-4: point 1 (xCoord1, yCoord1, zCoord1) and point 4 (xCoord4, yCoord4, zCoord4) are
// the inboard and outboard ends of the leading edge, given in the coordinate system positionFrameId (0 is the basic
// system); point 2 is rootChord behind point 1 and point 3 tipChord behind point 4, measured along the x axis of the
// aerodynamic coordinate system of the AeroUnsteadyParams or AeroStaticParams card. A chord that is 0.0 makes a
// triangle; the two are never both 0.0.
//
// The boxes are the panel divided by the division points of the span and the chord: spanBoxCount (chordBoxCount) equal
// divisions when it is positive, else the division points of the AeroFactorList spanDivisionListId
// (chordDivisionListId), which are fractions of the span (chord) and are one more than the boxes. The boxes are
// numbered from id on, along the chord first and then span by span (box = id + span index * chord boxes + chord index):
// the IDs id to id + boxes - 1 belong to this card (the ReferenceTarget::AeroBox of the splines and the AeroBoxList
// cards). propId names an AeroLiftingPanelProp and is required even when it lists no body. interferenceGroupId is the
// interference group: boxes of different groups do not interact.
//
// A blank spanBoxCount or chordBoxCount is 0 (the list is used); spanDivisionListId and chordDivisionListId are used
// only when the number of boxes is 0 (the card keeps both when both are given, as the format allows).
struct AeroLiftingPanelCard
{
    base::EntityId id = 0;
    base::EntityId propId = 0;
    base::EntityId positionFrameId = 0;
    std::int32_t spanBoxCount = 0;
    std::int32_t chordBoxCount = 0;
    base::EntityId spanDivisionListId = 0;
    base::EntityId chordDivisionListId = 0;
    base::EntityId interferenceGroupId = 0;
    std::array<double, 3> point1 =
        {}; // xCoord1, yCoord1, zCoord1: the inboard end of the leading edge, in positionFrameId
    double rootChord = 0.0;
    std::array<double, 3> point4 =
        {}; // xCoord4, yCoord4, zCoord4: the outboard end of the leading edge, in positionFrameId
    double tipChord = 0.0;
};

} // namespace oor::model
