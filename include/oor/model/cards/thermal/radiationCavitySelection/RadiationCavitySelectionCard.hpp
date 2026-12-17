#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <vector>

namespace oor::model
{

// One RadiationCavitySelection card: the radiation cavities that take part in the enclosure radiation analysis.
//
// Record: RadiationCavitySelection;<cavities: cavityId>
// The cavities continue over as many lines as needed.
struct RadiationCavitySelectionCard
{
    std::vector<base::EntityId> cavities;
};

} // namespace oor::model
