#pragma once

#include "oor/base/ids/EntityId.hpp"

namespace oor::model
{

// One temperature of an AxisymConeTemperatureLoad card: the temperature of a ring of a conical shell model at an
// azimuth angle.
//
// Record: AxisymConeTemperatureLoad;id1;ringId1;phiAngle1;temperature1;id2;ringId2;phiAngle2;temperature2
// A card holds one or two such groups, each for a set of its own: the groups are separate objects here, one row each,
// and are written as cards of their own. AxisymConeTemperatureLoad needs an AxisymConeControl card in the deck.
struct AxisymConeTemperatureLoadCard
{
    base::EntityId id = 0;
    base::EntityId ringId = 0; // ringId: an AxisymConeRing
    double phi = 0.0;          // the azimuth angle, in degrees
    double temperature = 0.0;
};

} // namespace oor::model
