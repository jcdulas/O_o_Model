#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstdint>
#include <vector>

namespace oor::model
{

// A run of grid points of a SinglePointConstrList card: a single point (first == last) or "first through last".
struct NodeRun
{
    base::EntityId first = 0;
    base::EntityId last = 0;

    [[nodiscard]] bool operator==(const NodeRun&) const noexcept = default;
};

// One SinglePointConstrList card: single point constraints on a list of grid points.
//
// Record: SinglePointConstrList;id;components;<nodes: node>
// or: SinglePointConstrList;id;components;node1;Through;node2
// The list is kept as written: single points and Through ranges, in order.
struct SinglePointConstrListCard
{
    base::EntityId id = 0;
    std::int32_t components = 0; // the digits of C as one number: 123 for "123", 0 for scalar points
    std::vector<NodeRun> nodes;
};

} // namespace oor::model
