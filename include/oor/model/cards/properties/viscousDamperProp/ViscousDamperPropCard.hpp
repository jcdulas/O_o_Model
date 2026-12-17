#pragma once

#include "oor/base/ids/EntityId.hpp"

namespace oor::model
{

// One viscous damper property of a ViscousDamperProp card.
//
// Record: ViscousDamperProp;id1;extensionalDamping1;rotationalDamping1;id2;extensionalDamping2;rotationalDamping2
//
// A card with two properties gives two ViscousDamperPropCard values, each written as a card of its own. A blank
// rotationalDamping is 0.0 (it is a real, and decks often leave it out).
struct ViscousDamperPropCard
{
    base::EntityId id = 0;
    double extensionalDamping = 0.0; // viscous damping for extension, force per unit velocity
    double rotationalDamping = 0.0;  // viscous damping for rotation, moment per unit velocity
};

} // namespace oor::model
