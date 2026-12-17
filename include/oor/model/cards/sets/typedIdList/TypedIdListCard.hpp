#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/sets/DofLists.hpp"

#include <cstdint>
#include <vector>

namespace oor::model
{

// kind: what the IDs of a TypedIdList are. RigidIncluded and RigidExcluded select the rigid elements a
// MultiPointConstrSelection command includes or excludes: they are elements here, as the rigid elements share the
// element ID space.
enum class TypedIdListKind : std::uint8_t
{
    Grid,          // Node
    Element,       // Elements
    Point,         // GeomPoint
    Property,      // Property
    RigidIncluded, // RigidIncluded
    RigidExcluded, // RigidExcluded
    Module         // Module
};

// One TypedIdList card: a list of grid points, elements, points, properties or modules that other cards refer to.
//
// Record: TypedIdList;id;kind;<members: memberId>
// or, with ranges: TypedIdList;id;kind;memberId1;Through;memberId2
// The list is kept as written: single IDs and Through ranges, in order. The IDs are not negative (the format allows
// zero). Several cards may have the same id: they are one set.
struct TypedIdListCard
{
    base::EntityId id = 0;
    TypedIdListKind kind = TypedIdListKind::Grid;
    std::vector<IdRun> ids;
};

} // namespace oor::model
