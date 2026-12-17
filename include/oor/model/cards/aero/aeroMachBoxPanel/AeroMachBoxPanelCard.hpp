#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>

namespace oor::model
{

// One AeroMachBoxPanel card: the edges of an aerodynamic surface for the Mach box method (SOL 145, 146 and 200 only).
// The card gives the planform; the cranks of the edges and the control surfaces are on the AeroMachBoxProp that propId
// names.
//
// Record: AeroMachBoxPanel;id;propId;positionFrameId;wingPointListId;controlPointListId1;controlPointListId2;xCoord1;
//     yCoord1;zCoord1;rootChord;xCoord4;yCoord4;zCoord4;tipChord
// The planform is the trapezoid of AeroLiftingPanel: point 1 (xCoord1, yCoord1, zCoord1) and point 4 (xCoord4, yCoord4,
// zCoord4) are the ends of the leading edge, in the coordinate system positionFrameId (0 is the basic system); point 2
// is rootChord behind point 1 and point 3 tipChord behind point 4, along the x axis of the aerodynamic coordinate
// system. rootChord is positive, tipChord is not negative (it may be 0.0, a triangle); the two are not both zero.
//
// The Mach boxes are not part of the model: the card lists the aerodynamic grid points, which do not depend on the Mach
// number. wingPointListId is the AeroFactorList whose values are the (x, y) pairs of the points that carry the
// structural interpolation of the wing, in the system of the element, and controlPointListId1 and controlPointListId2
// are the AeroFactorList cards of the points of the first and second control surface, when there are any (blank is 0:
// the card keeps zeros). The points are numbered from id on, those of wingPointListId first, then controlPointListId1,
// then controlPointListId2: the card owns one ID a pair (the ReferenceTarget::AeroBox of an AeroSurfaceSpline,
// AeroBeamSpline or AeroSplineEquation). The rules between cards are not checked here: each list holds an even number
// of values, controlPointListId1 is given for one control surface and both lists for two (the controlSurfaceCount of
// the AeroMachBoxProp), and the id is unique among the aerodynamic elements (the format says all the elements; the
// model keeps the AeroLiftingPanel, AeroBody, AeroMachBoxPanel, AeroStripPanel, AeroPistonPanel together and apart from
// the structural elements, as AeroLiftingPanel does).
//
// Fields 7 and 8 are blank cells of the layout: a value there, or after tipChord, is refused. A blank xCoord1, yCoord1,
// zCoord1, xCoord4, yCoord4, zCoord4 or tipChord is 0.0, as for the other aerodynamic panel or body cards.
struct AeroMachBoxPanelCard
{
    base::EntityId id = 0;
    base::EntityId propId = 0;
    base::EntityId positionFrameId = 0;
    base::EntityId wingPointListId = 0;
    base::EntityId controlPointListId1 = 0; // 0 when blank
    base::EntityId controlPointListId2 = 0; // 0 when blank
    std::array<double, 3> point1 =
        {}; // xCoord1, yCoord1, zCoord1: the inboard end of the leading edge, in positionFrameId
    double rootChord = 0.0;
    std::array<double, 3> point4 =
        {}; // xCoord4, yCoord4, zCoord4: the outboard end of the leading edge, in positionFrameId
    double tipChord = 0.0;
};

} // namespace oor::model
