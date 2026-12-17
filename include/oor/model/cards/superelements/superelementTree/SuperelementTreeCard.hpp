#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <vector>

namespace oor::model
{

// One SuperelementTree card: the superelements that are upstream of one, which gives the order of the reduction.
//
// Record: SuperelementTree;superelementId;<upstreamSuperelements: upstreamSuperelementId>
// superelementId is the downstream superelement (0 is the residual structure: the format asks for an entry for every
// superelement that is not a tip, the residual structure included), upstreamSuperelementId<i> the superelements
// upstream of it. Several cards may have the same superelementId. A superelement is upstream of at most one other, so
// it appears once in the upstreamSuperelementId<i> of all the cards. The card is the alternate form of the
// DirectTable,SuperelementTree record, which it makes unnecessary. A card that lists no upstream superelement is
// refused. The superelementId of a card is not its ID: the tree is made of the cards together.
struct SuperelementTreeCard
{
    base::EntityId superelementId = 0;
    std::vector<base::EntityId> upstream;

    [[nodiscard]] bool operator==(const SuperelementTreeCard&) const noexcept = default;
};

} // namespace oor::model
