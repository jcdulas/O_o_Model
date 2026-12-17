#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/sets/DofLists.hpp"

#include <cstdint>
#include <vector>

namespace oor::model
{

// One SuperelementGeneralizedDofSetList card: the degrees of freedom components of a list of points that a superelement
// uses as generalized degrees of freedom (q-set).
//
// Record: SuperelementGeneralizedDofSetList;superelementId;components;<nodes: node>
// or, with ranges: SuperelementGeneralizedDofSetList;superelementId;components;node1;Through;node2
// superelementId is a primary superelement, and the points are those of that superelement (its part, when the deck has
// one). components holds the digits of the components as one number (0 for scalar points). The points are kept as
// written: single points and Through ranges, in order; the points between the ends of a range need not exist. The rules
// of SuperelementGeneralizedDofSet apply (SuperelementGeneralizedDofSetList is its alternate form). The card has no ID
// of its own.
struct SuperelementGeneralizedDofSetListCard
{
    base::EntityId superelementId = 0;
    std::int32_t components = 0;
    std::vector<IdRun> points;

    [[nodiscard]] bool operator==(const SuperelementGeneralizedDofSetListCard&) const noexcept = default;
};

} // namespace oor::model
