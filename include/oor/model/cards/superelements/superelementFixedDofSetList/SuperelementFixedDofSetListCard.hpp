#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/sets/DofLists.hpp"

#include <cstdint>
#include <vector>

namespace oor::model
{

// One SuperelementFixedDofSetList card: the degrees of freedom components of a list of exterior points of a
// superelement that are fixed (b-set).
//
// Record: SuperelementFixedDofSetList;superelementId;components;<nodes: node>
// or, with ranges: SuperelementFixedDofSetList;superelementId;components;node1;Through;node2
// superelementId is the superelement, and the points are those of that superelement (its part, when the deck has one).
// components holds the digits of the components as one number (0 for scalar points). The points are kept as written:
// single points and Through ranges, in order. The rules of SuperelementFixedDofSet apply (SuperelementFixedDofSetList
// is its alternate form). The card has no ID of its own.
struct SuperelementFixedDofSetListCard
{
    base::EntityId superelementId = 0;
    std::int32_t components = 0;
    std::vector<IdRun> points;

    [[nodiscard]] bool operator==(const SuperelementFixedDofSetListCard&) const noexcept = default;
};

} // namespace oor::model
