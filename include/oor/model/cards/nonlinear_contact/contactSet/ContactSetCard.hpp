#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <vector>

namespace oor::model
{

// One contact pair of a ContactSet: the source (contactor) and target regions, the friction and the search distances.
struct ContactSetPair
{
    base::EntityId sourceRegionId = 0; // sourceRegionId<i>: the source region
    base::EntityId targetRegionId = 0; // targetRegionId<i>: the target region
    double friction = 0.0;             // friction<i>: static friction coefficient, not negative
    double minimumDistance = 0.0;      // minimumDistance<i>: minimum search distance
    double maximumDistance = 0.0;      // maximumDistance<i>: maximum search distance

    [[nodiscard]] bool operator==(const ContactSetPair&) const noexcept = default;
};

// One ContactSet card: a contact set of the older contact definition (SOLs 101, 601 and 701 of other implementations of
// the format: the contact pairs between regions, with a friction and a search distance each). A Case Control
// ContactSetSelection command selects the set directly or through a ContactSetUnion, a ContactControlParams or
// ContactSurfaceParams with the same number gives it parameters. The format does not describe this card; it is read as
// below.
//
// Record: ContactSet;id;<pairs: sourceRegionId;targetRegionId;friction;minimumDistance;maximumDistance>
// id is the number of the set. The regions are numbers of ContactElemSurface cards (or of the ContactElemSurface cards
// card of another implementation, which the library does not type), so they are not looked up. A blank friction,
// minimumDistance or maximumDistance is 0.0; every field of a line that is not part of a pair is blank. The card needs
// at least one pair.
struct ContactSetCard
{
    base::EntityId id = 0;
    std::vector<ContactSetPair> pairs;
};

} // namespace oor::model
