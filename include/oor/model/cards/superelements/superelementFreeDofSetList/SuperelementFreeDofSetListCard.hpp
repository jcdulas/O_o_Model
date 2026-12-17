#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/sets/DofLists.hpp"

#include <cstdint>
#include <vector>

namespace oor::model
{

// One SuperelementFreeDofSetList card: the degrees of freedom components of a list of exterior points of a superelement
// that are free (c-set).
//
// Record: SuperelementFreeDofSetList;superelementId;components;<nodes: node>
// or, with ranges: SuperelementFreeDofSetList;superelementId;components;node1;Through;node2
// or: SuperelementFreeDofSetList;superelementId;All
// superelementId is the superelement, and the points are those of that superelement (its part, when the deck has one).
// components holds the digits of the components as one number (0 for scalar points). The points are kept as written:
// single points and Through ranges, in order. With the word All (where components is) every exterior degree of freedom
// is free: `all` is set and the card has no component and no point. In the alternate forms the points need not exist or
// be exterior, and the ones that are not give one warning and are ignored. The card has no ID of its own.
struct SuperelementFreeDofSetListCard
{
    base::EntityId superelementId = 0;
    std::int32_t components = 0;
    std::vector<IdRun> points;
    bool all = false;

    [[nodiscard]] bool operator==(const SuperelementFreeDofSetListCard&) const noexcept = default;
};

} // namespace oor::model
