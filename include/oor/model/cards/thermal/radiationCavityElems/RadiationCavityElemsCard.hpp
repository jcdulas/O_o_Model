#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/thermal/ThermalRuns.hpp"

#include <optional>
#include <vector>

namespace oor::model
{

// One RadiationCavityElems card: the surface elements of a radiation enclosure.
//
// Record: RadiationCavityElems;cavityId;matrixKind;<elements: elemId>
// or, with a range: ... elemId1 "Through" elemId2. An element ID is not zero and may be negative: -EID is the back face
// of the surface element. matrixKind is 1 to 4, or -n (the first n elements may lose energy to space); a blank
// matrixKind is the program's choice (1 without an ambient element, 4 with one), kept as `std::nullopt` because it
// depends on the RadiationCavity.
struct RadiationCavityElemsCard
{
    base::EntityId cavityId = 0;
    std::optional<int> matrixKind;
    std::vector<ThermalRun> elements;
};

} // namespace oor::model
