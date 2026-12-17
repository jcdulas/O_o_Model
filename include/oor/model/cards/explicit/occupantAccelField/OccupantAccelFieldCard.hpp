#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <string>
#include <vector>

namespace oor::model
{

// One OccupantAccelField card (SOL 700): an acceleration field, usually a crash pulse, that is applied to segments of
// the dummy of an external occupant model. The acceleration at time t is the direction (directionX, directionY,
// directionZ) times scaleFactor times the value of the table that a transient load of the set interpolates at t; the
// solver multiplies it by the mass of each segment named on the card and adds the force as an external load.
//
// Record: OccupantAccelField;setId;scaleFactor;directionX;directionY;directionZ;<segmentNames: segmentName>
// fields 1 to 6, then the names from field 9 on, eight to a line. setId is the number of a set of loads: a transient
// load names it in its excitationId, with a TYPE of zero, which is why the table says it defines an excitation set.
// Several OccupantAccelField cards may exist, and the cards that share a setId are one set. The names are those of the
// B.2 entries of the input file of the occupant model, which is not part of the deck: they refer to no card.
//
// a common deck has a zero in fields 7 and 8 although the format leaves them blank; those two fields are read when
// they hold a zero and are not kept, so such a card reads without an error and is written without them.
struct OccupantAccelFieldCard
{
    base::EntityId setId = 0; // the set a transient load excites
    double scaleFactor = 1.0; // not negative
    double directionX = 0.0;  // the direction of the acceleration, at least one component is not zero
    double directionY = 0.0;
    double directionZ = 0.0;
    std::vector<std::string> names; // the occupant segments the field acts on, in upper case, at least one
};

} // namespace oor::model
