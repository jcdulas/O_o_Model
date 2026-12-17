#pragma once

#include "oor/base/ids/EntityId.hpp"

namespace oor::model
{

// One scalar damper property of a DamperProp card.
//
// Record: DamperProp;id1;damping1;id2;damping2;id3;damping3;id4;damping4
//
// A card with several properties gives one DamperPropCard value each, written as a card of its own, so that every
// property can be renumbered or deleted alone (as a SpringProp with two springs is).
struct DamperPropCard
{
    base::EntityId id = 0;
    double damping = 0.0; // force per unit velocity
};

} // namespace oor::model
