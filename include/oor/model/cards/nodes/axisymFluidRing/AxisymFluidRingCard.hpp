#pragma once

#include "oor/base/ids/EntityId.hpp"

namespace oor::model
{

// One fluid point of an AxisymFluidRing card: a circle of an axisymmetric fluid model (it needs an AxisymFluidControl
// card in the deck, which is a rule between cards).
//
// Record: AxisymFluidRing;firstId;firstPosition1;firstPosition2;firstPosition3;secondId;secondPosition1;
//     secondPosition2;secondPosition3
// so the library keeps one point per row (`AxisymFluidRingFormat::readAll` gives them) and writes each as a card of its
// own.
//
// id is a number below 500000 in the node ID space (the format: unique with respect to the scalar, structural and fluid
// points). position1, position2 and position3 are the coordinates in the system of the frameId of the
// AxisymFluidControl card: (r, phi, z) for a cylindrical system and (rho, theta, phi) for a spherical one, the angle
// theta in degrees. position1 is above zero. The format says phi must be blank or zero, which is the second field of
// the cylindrical system and the third of the spherical one; only the AxisymFluidControl tells which, so the card keeps
// both blanks as 0.0 and the check of phi is a rule between cards. A blank position2 or position3 is 0.0.
struct AxisymFluidRingCard
{
    base::EntityId id = 0;
    double position1 = 0.0;
    double position2 = 0.0;
    double position3 = 0.0;
};

} // namespace oor::model
