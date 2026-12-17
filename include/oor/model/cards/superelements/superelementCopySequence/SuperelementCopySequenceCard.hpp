#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <vector>

namespace oor::model
{

// One SuperelementCopySequence card: the order of the exterior points of a primary superelement that an identical or
// mirror image copy of it follows.
//
// Record: SuperelementCopySequence;superelementId;primarySuperelementId;<nodes: node>
// It goes with the SuperelementCopyPoints card of the secondary superelement superelementId, which lists the exterior
// points of the copy in the order of the exterior points of the primary superelement primarySuperelementId; the
// SuperelementCopySequence says another correspondence when the points of the SuperelementCopyPoints are not in that
// order. The nodes<i> are the exterior points of the primary superelement, in the order the copy's points follow.
// superelementId is the number as the SuperelementCopyPoints writes it (it may carry the code of the mirror), so it is
// not a reference to a superelement; primarySuperelementId is one, and the points are those of that superelement. A
// card that lists no point is refused.
struct SuperelementCopySequenceCard
{
    base::EntityId superelementId = 0;
    base::EntityId primarySuperelementId = 0;
    std::vector<base::EntityId> points;

    [[nodiscard]] bool operator==(const SuperelementCopySequenceCard&) const noexcept = default;
};

} // namespace oor::model
