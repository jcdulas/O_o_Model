#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <cstdint>
#include <string>

namespace oor::model
{

// One GeomSinglePointConstr card: a single point constraint on the finite element grid of a geometric entity (a curve,
// a surface, an ElementFace).
//
// Record: GeomSinglePointConstr;id;components;entityType;entityId
// The card is not in the format list (it is a geometry entry of the p-version pre-processing); the layout is the one
// above (`GeomSinglePointConstr 1 3 ElementFace 1001`, `GeomSinglePointConstr, 1, 3, GeomCurve, 102`). id is selected
// by the SinglePointConstr Case Control command. components holds the digits 1 to 6 of the constrained components as
// one number. entityType is the name of the kind of geometric entity (ElementFace, GeomCurve, GeomSurface, ...), kept
// as written; ID is the ID of that entity.
struct GeomSinglePointConstrCard
{
    base::EntityId id = 0;
    std::int32_t components = 0;
    std::string entityType;
    base::EntityId entityId = 0;
};

} // namespace oor::model
