#pragma once

#include "oor/base/ids/EntityId.hpp"

namespace oor::model
{

// One DamperPropFreq card: the frequency dependent property of the DamperProp with the same ID.
//
// Record: DamperPropFreq;id;dampingTableId
//
// The ID is the one of the DamperProp it extends (the card has an ID space of its own: one DamperPropFreq per
// DamperProp). dampingTableId is the TableDynamic entry of the damping force per unit velocity against frequency, 0
// when blank.
struct DamperPropFreqCard
{
    base::EntityId id = 0;
    base::EntityId dampingTableId = 0;
};

} // namespace oor::model
