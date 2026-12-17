#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <cstdint>
#include <vector>

namespace oor::model
{

// One term of a MultiPointConstrAxisym equation: coefficient<j> times component components<j> of ring
// ringId<j> at harmonic harmonicId<j>.
struct MultiPointConstrAxisymTerm
{
    base::EntityId ringId = 0;  // ringId<j>: an AxisymConeRing point
    std::int32_t harmonic = 0;  // harmonicId<j>
    std::int32_t component = 0; // components<j>: one of 1 to 6
    double coefficient = 0.0;   // coefficient<j>

    [[nodiscard]] bool operator==(const MultiPointConstrAxisymTerm&) const noexcept = default;
};

// One MultiPointConstrAxisym card: a multipoint constraint equation of a conical shell, the sum of coefficient<j> *
// u(ringId<j>, harmonicId<j>, components<j>) = 0. The first term is the dependent degree of freedom, so its coefficient
// is not zero.
//
// Record: MultiPointConstrAxisym;id;<terms: ringId;harmonicId;components;coefficient>
// The terms are four fields each, from field 5 on (fields 2 to 4 are blank), continuing over the continuation lines.
// harmonicId may be 0 (the format asks for a positive one, but harmonic 0 exists).
struct MultiPointConstrAxisymCard
{
    base::EntityId id = 0;
    std::vector<MultiPointConstrAxisymTerm> terms;
};

} // namespace oor::model
