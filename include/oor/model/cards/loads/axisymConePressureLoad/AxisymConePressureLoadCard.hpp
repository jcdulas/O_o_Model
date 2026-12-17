#pragma once

#include "oor/base/ids/EntityId.hpp"

namespace oor::model
{

// One AxisymConePressureLoad card: the static pressure on a conical shell element, the one between two rings over an
// azimuthal sector. The card needs an AxisymConeControl card in the deck, which is a rule between cards, and a
// LoadCombination Case Control command that selects its set.
//
// Record: AxisymConePressureLoad;id;pressure;ringId1;ringId2;phiAngle1;phiAngle2
//
// id is a load set number, shared with the other loads (IdSpace::Group). pressure is the pressure and ringId1 and
// ringId2 the numbers of the two AxisymConeRing cards (node references). phiAngle1 and phiAngle2 are the azimuthal
// angles in degrees, phiAngle2 above phiAngle1; for a loading over 360 degrees they are 0.0 and 360.0.
//
// The format gives no default for the angles. The card reads a blank phiAngle1 as 0.0 and a blank phiAngle2 as 360.0,
// which are the values for the whole circumference; the values are stored and always written, so that the card the
// writer gives is the one the format describes.
struct AxisymConePressureLoadCard
{
    static constexpr double DEFAULT_PHI_ANGLE1 = 0.0;
    static constexpr double DEFAULT_PHI_ANGLE2 = 360.0;

    base::EntityId id = 0;
    double pressure = 0.0;
    base::EntityId ringId1 = 0;
    base::EntityId ringId2 = 0;
    double phiAngle1 = DEFAULT_PHI_ANGLE1;
    double phiAngle2 = DEFAULT_PHI_ANGLE2;
};

} // namespace oor::model
