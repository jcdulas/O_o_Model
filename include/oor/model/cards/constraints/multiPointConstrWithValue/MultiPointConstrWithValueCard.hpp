#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <cstdint>
#include <vector>

namespace oor::model
{

// One independent term of a non-homogeneous multipoint constraint: coefficient coefficients<i> times component
// componentList<i> of point nodes<i>.
struct MultiPointConstrWithValueTerm
{
    base::EntityId node = 0;    // nodes<i>: a grid or scalar point
    std::int32_t component = 0; // componentList<i>: one of 1 to 6 for a grid point, 0 (blank) for a scalar point
    double coefficient = 0.0;   // coefficients<i>: the format default is 0.0

    [[nodiscard]] bool operator==(const MultiPointConstrWithValueTerm&) const noexcept = default;
};

// One MultiPointConstrWithValue card: the multipoint constraint equation  Am * u(node<m>, components<m>) + sum of
// coefficients<i> * u(nodes<i>, componentList<i>) = Ym, which is the MultiPointConstr with a right hand side. The first
// group is the dependent degree of freedom (an equation marker: with Parameter AutoDependentSet,Yes The solver may
// choose another one), then come the independent terms.
//
// Record: MultiPointConstrWithValue;id;dependentNode;dependentComponents;dependentCoefficient;rightHandSide;
//     <terms: node;components;coefficient>
// The independent terms go two by two on a continuation line, in the second to fourth and the fifth to seventh field of
// the line (the first field of the line and the last one are blank), as the terms of a MultiPointConstr do: the first
// term is in field 10 of the card, the third in field 18. The coefficient dependentCoefficient is not zero;
// rightHandSide is 0.0 when blank; a coefficient coefficients<i> of a blank field is 0.0. A card may hold no
// independent term (Am * um = Ym). The component of a scalar point is blank or 0 and the card keeps 0; the format also
// lets the dependent term of a scalar point be 1, which is kept as it is. The id is the number the MultiPointConstr
// Case Control command selects, so it is in the constraint category, and a MultiPointConstrValueByLoad of the same id
// in the load category gives the right hand side a value of a load step.
struct MultiPointConstrWithValueCard
{
    base::EntityId id = 0;
    base::EntityId node = 0;    // dependentNode
    std::int32_t component = 0; // dependentComponents
    double coefficient = 0.0;   // dependentCoefficient
    double value = 0.0;         // rightHandSide
    std::vector<MultiPointConstrWithValueTerm> terms;
};

} // namespace oor::model
