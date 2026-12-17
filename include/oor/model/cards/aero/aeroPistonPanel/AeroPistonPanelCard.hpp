#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstdint>

namespace oor::model
{

// One AeroPistonPanel card: an aerodynamic macro element for piston theory, a panel cut into strips that span the
// whole chord.
//
// Record: AeroPistonPanel;id;propId;positionFrameId;spanBoxCount;spanDivisionListId;theory;thicknessIntegralListId;
//     xCoord1;yCoord1;zCoord1;rootChord;xCoord4;yCoord4;zCoord4;tipChord
// The planform, the strips and their numbering are those of AeroStripPanel: point 1 (xCoord1, yCoord1, zCoord1) and
// point 4 (xCoord4, yCoord4, zCoord4) are the ends of the leading edge in the system positionFrameId (0 is the basic
// system), point 2 is rootChord behind point 1 and point 3 tipChord behind point 4 along the aerodynamic x axis, a
// chord of 0.0 makes a triangle and the two are never both 0.0. spanBoxCount equal strips when it is positive, else the
// division points of the AeroFactorList spanDivisionListId. propId names an AeroPistonProp.
//
// theory selects the theory that gives the aerodynamic coefficients: 0 or blank is piston theory, 1 is van Dyke's
// theory without a sweep correction, 2 is van Dyke's theory with the correction for the sweep of the leading edge.
// Another passage of the format pairs 0 and 1 the other way round; the description of the field is the one followed,
// and the card only keeps the number. thicknessIntegralListId is the ID of an AeroFactorList that gives the thickness
// integrals directly; zero or blank means the integrals are computed from the AeroPistonProp data, and the card keeps
// 0.
//
// Field 8 is a blank cell of the layout: a value there, or after tipChord, is refused.
struct AeroPistonPanelCard
{
    base::EntityId id = 0;
    base::EntityId propId = 0;
    base::EntityId positionFrameId = 0;
    std::int32_t spanBoxCount = 0;
    base::EntityId spanDivisionListId = 0;
    std::int32_t theory = 0;                    // 0 (piston theory), 1 or 2 (van Dyke's theory)
    base::EntityId thicknessIntegralListId = 0; // an AeroFactorList of thickness integrals, 0 when blank
    std::array<double, 3> point1 =
        {}; // xCoord1, yCoord1, zCoord1: the inboard end of the leading edge, in positionFrameId
    double rootChord = 0.0;
    std::array<double, 3> point4 =
        {}; // xCoord4, yCoord4, zCoord4: the outboard end of the leading edge, in positionFrameId
    double tipChord = 0.0;
};

} // namespace oor::model
