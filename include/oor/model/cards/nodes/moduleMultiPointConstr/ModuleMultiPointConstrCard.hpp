#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/nodes/ModuleIds.hpp"

#include <cstdint>
#include <vector>

namespace oor::model
{

// One term of a ModuleMultiPointConstr equation: the coefficient<j> times the component components<j> of
// the point node<j>, which is in the module moduleId<j>.
struct ModuleMultiPointConstrTerm
{
    ModuleId
        point; // moduleId<j> and node<j>: a grid or scalar point, and the module that defines it (0: main Bulk Data)
    std::int32_t component =
        0; // components<j>: one digit from 1 to 6 for a grid point, 0 (blank) or 1 for a scalar point
    double coefficient = 0.0; // coefficient<j>

    [[nodiscard]] bool operator==(const ModuleMultiPointConstrTerm&) const noexcept = default;
};

// One ModuleMultiPointConstr card: a multipoint constraint equation, the sum of coefficient<j> * u(node<j>,
// components<j>) = 0, whose points may lie in different modules (the multi-module counterpart of the MultiPointConstr,
// whose rules apply). The first term is the dependent degree of freedom, so its coefficient is not zero. A module is a
// [model;ModuleSection] section of the deck, which the library keeps as text; module 0 (a blank field) is the main Bulk
// Data.
//
// Record: ModuleMultiPointConstr;id;moduleId1;node1;components1;coefficient1;<terms: moduleId;node;components;
//     coefficient>
// A term is four fields. The first sits next to id and the line is then blank up to its end; the other terms follow
// each other two on a line from field 9 (the first field of a continuation line is the marker, not a field of the
// card). The card belongs in the main Bulk Data (a rule of the deck, not of the card).
//
// The id is selected by the Case Control MultiPointConstrSelection command. The terms with a blank coefficient other
// than coefficient1 are 0.0.
struct ModuleMultiPointConstrCard
{
    base::EntityId id = 0;
    std::vector<ModuleMultiPointConstrTerm> terms; // at least one
};

} // namespace oor::model
