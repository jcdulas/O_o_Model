#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/sets/DofLists.hpp"

#include <vector>

namespace oor::model
{

// One SuperelementFreeDofSet card: degrees of freedom of the exterior points of a superelement that are free (c-set) in
// the component mode synthesis.
//
// Record: SuperelementFreeDofSet;superelementId;node1;components1;node2;components2;node3;components3;<pairs: node;
//     components>
// and, for more than three points, the pairs ID components on the continuation lines, four to a line (field 9 on).
// node<i> is a grid or scalar point, components<i> the digits of its components as one number (0 for a scalar point).
// superelementId is the superelement, and the points are those of that superelement (its part, when the deck has one).
// Exterior points are fixed (b-set) unless listed here or on a SuperelementSupport; the degrees of freedom form members
// of the c-set, which no other set shares. The card has no ID of its own.
struct SuperelementFreeDofSetCard
{
    base::EntityId superelementId = 0;
    std::vector<DofPair> dofs;

    [[nodiscard]] bool operator==(const SuperelementFreeDofSetCard&) const noexcept = default;
};

} // namespace oor::model
