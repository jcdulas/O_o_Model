#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <cstdint>
#include <vector>

namespace oor::model
{

// A degree of freedom of an AxisymConeSupport: a ring, a harmonic, and the digits of the conical shell degrees of
// freedom of the ring at that harmonic as one number.
struct AxisymConeSupportDof
{
    base::EntityId ring = 0;
    base::EntityId harmonic = 0;
    std::int32_t components = 0;

    [[nodiscard]] bool operator==(const AxisymConeSupportDof&) const noexcept = default;
};

// One AxisymConeSupport card: the fictitious supports of a conical shell free body, the determinate reactions of the
// analysis.
//
// Record: AxisymConeSupport;<dofs: ringId;harmonicId;components>
// The format draws two triples to a line and says up to 12 degrees of freedom may be on one card; the card keeps the
// triples in a list and writes them two to a line, the next ones on the continuation lines (fields 9 and 12, 17 and 20,
// ...). ringId<i> is the number of a ring (an AxisymConeRing card), harmonicId<i> a harmonic number (the format asks
// for a positive integer, but the first harmonic is 0 and the cards that name harmonics elsewhere,
// MultiPointConstrAxisym and SinglePointConstrAxisym, take 0 or more, so this card does too) and components<i> any
// unique combination of the digits 1 to 6. The model does not look the ring up (AxisymConeRing is not typed). The card
// is allowed only when the deck has an AxisymConeControl card, and its degrees of freedom may not be on a
// MultiPointConstrAxisym, SinglePointConstrAxisym or AxisymOmittedDofSet card. It has no ID.
struct AxisymConeSupportCard
{
    static constexpr std::size_t MAX_DOFS = 12;

    std::vector<AxisymConeSupportDof> dofs;

    [[nodiscard]] bool operator==(const AxisymConeSupportCard&) const noexcept = default;
};

} // namespace oor::model
