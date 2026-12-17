#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <cstdint>
#include <vector>

namespace oor::model
{

// One term of a multipoint constraint equation: coefficient<j> times component components<j> of point
// node<j>.
struct MultiPointConstrTerm
{
    base::EntityId node = 0;    // node<j>: a grid or scalar point
    std::int32_t component = 0; // components<j>: one of 1 to 6 for a grid point, 0 (blank) for a scalar point
    double coefficient = 0.0;   // coefficient<j>

    [[nodiscard]] bool operator==(const MultiPointConstrTerm&) const noexcept = default;
};

// One MultiPointConstr card: a multipoint constraint equation, the sum of coefficient<j> * u(node<j>, components<j>) =
// 0. The first term is the dependent degree of freedom, so its coefficient is not zero.
//
// Record: MultiPointConstr;id;<terms: node;components;coefficient>
// The terms go two by two on a line, in the second to fourth and the fifth to seventh field of the line (the first
// field of a continuation line and the last one of every line are blank).
struct MultiPointConstrCard
{
    base::EntityId id = 0;
    std::vector<MultiPointConstrTerm> terms;
};

} // namespace oor::model
