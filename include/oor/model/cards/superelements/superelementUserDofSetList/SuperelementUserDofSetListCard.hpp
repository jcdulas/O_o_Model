#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/sets/DofLists.hpp"

#include <cstdint>
#include <string>
#include <vector>

namespace oor::model
{

// One SuperelementUserDofSetList card: the degrees of freedom components of a list of points of a superelement in a set
// the user names.
//
// Record: SuperelementUserDofSetList;superelementId;setName;components;<nodes: node>
// or, with ranges: SuperelementUserDofSetList;superelementId;setName;components;node1;Through;node2
// superelementId is the superelement, and the points are those of that superelement (its part, when the deck has one).
// setName is one to four characters or ZERO followed by a set name (see SuperelementUserDofSet), kept in upper case.
// components holds the digits of the components as one number (0 for scalar points). The points are kept as written:
// single points and Through ranges, in order; all the points of a range are in the set. The card has no ID of its own.
struct SuperelementUserDofSetListCard
{
    base::EntityId superelementId = 0;
    std::string setName;
    std::int32_t components = 0;
    std::vector<IdRun> points;

    [[nodiscard]] bool operator==(const SuperelementUserDofSetListCard&) const noexcept = default;
};

} // namespace oor::model
