#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/loads/ElementRuns.hpp"

#include <vector>

namespace oor::model
{

// One ShellPressureLoad card: a uniform pressure normal to a list of shell elements (ShellQuad4, ShearPanel4,
// ShellTria3).
//
// Record: ShellPressureLoad;id;pressure;<elements: elemId>
// or, with ranges: ShellPressureLoad;id;pressure;elemId1;Through;elemId2
// The list is kept as written: single elements, or one Through range (the alternate format, which has no other
// element). The elements continue over as many lines as needed (the format accepts long lists).
struct ShellPressureLoadCard
{
    base::EntityId id = 0;
    double pressure = 0.0;
    std::vector<ElementRun> elements;
};

} // namespace oor::model
