#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/sets/DofLists.hpp"

#include <cstdint>
#include <vector>

namespace oor::model
{

// One SuperelementReleasedDofs card: degrees of freedom of exterior grid points of a superelement that its connection
// leaves free.
//
// Record: SuperelementReleasedDofs;superelementId;components;<nodes: node>
// or, with ranges: SuperelementReleasedDofs;superelementId;components;node1;Through;node2
// or: SuperelementReleasedDofs;superelementId;components;All
// (no continuation line) superelementId is a superelement (never the residual structure), components the digits of the
// components as one number (1 to 6, each at most once). The points are kept as written: single points and Through
// ranges, in order, or `all` for the word All, which releases every exterior grid point. A point must be an exterior
// grid point of the superelement, which the model leaves to the check of the connection; the points of a Through range
// need not be. The card applies to the superelement solution sequences (SOL 101 to 200) and not to part superelements,
// whose points live in the part: the points are those of the superelement superelementId all the same.
struct SuperelementReleasedDofsCard
{
    base::EntityId superelementId = 0;
    std::int32_t components = 0;
    bool all = false;          // the word All: every exterior point
    std::vector<IdRun> points; // empty with All

    [[nodiscard]] bool operator==(const SuperelementReleasedDofsCard&) const noexcept = default;
};

} // namespace oor::model
