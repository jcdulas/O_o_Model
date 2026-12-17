#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <vector>

namespace oor::model
{

// One CosimulationSelection card (SOL 400): the co-simulation services an analysis uses, listed by the number of their
// CosimulationService.
//
// Record: CosimulationSelection;id;serviceId1;serviceId2;serviceId3
// The Case Control command CosimulationSelection selects the card by its id (the command is kept as text: a number
// that no card has is not reported). The format draws three services and says that only one is supported today; the
// card accepts the three of the layout, at least one, and refuses a service in a later field. A blank field between two
// services is skipped. The id is unique among the CosimulationSelection cards (IdSpace::PerCardType, category Other).
struct CosimulationSelectionCard
{
    base::EntityId id = 0;
    std::vector<base::EntityId> services; // serviceId1 to serviceId3: the CosimulationService cards
};

} // namespace oor::model
