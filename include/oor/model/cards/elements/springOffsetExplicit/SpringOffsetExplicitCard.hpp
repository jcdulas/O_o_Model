#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>

namespace oor::model
{

// One SpringOffsetExplicit card: a spring with offsets, for the SOL 700 explicit solver only.
//
// Record: SpringOffsetExplicit;id;propId;node1;node2
//
// propId names a SpringOffsetProp, a property card: the reference is a property reference and resolves. All
// four fields are required positive integers. The format says nothing about the two grid points being
// different, so the card does not require it.
struct SpringOffsetExplicitCard
{
    base::EntityId id = 0;
    base::EntityId propId = 0;
    std::array<base::EntityId, 2> nodes = {}; // node1 and node2
};

} // namespace oor::model
