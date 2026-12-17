#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <vector>

namespace oor::model
{

// A term of a SuperelementDesignLink: an independent design variable, the superelement it belongs to and its
// coefficient.
struct SuperelementDesignLinkTerm
{
    base::EntityId superelementId = 0; // the part superelement of the design variable
    base::EntityId designVarId = 0;    // the design variable (a DesignVar of that part)
    double coefficient = 0.0;

    [[nodiscard]] bool operator==(const SuperelementDesignLinkTerm&) const noexcept = default;
};

// One SuperelementDesignLink card: a design variable of one part superelement that depends linearly on design variables
// of other part superelements: dependentVarId = constant0 + multiplier * (coefficient1 * independentVarId1 +
// coefficient2 * independentVarId2 + ...), the DesignVarLink across the boundaries of the parts.
//
// Record: SuperelementDesignLink;id;dependentSuperelementId;dependentVarId;constant0;multiplier;
//     <terms: independentSuperelementId;independentVarId;coefficient>
// ID is the number of the card, unique among the SuperelementDesignLink cards (IdSpace::PerCardType);
// dependentSuperelementId and dependentVarId are the part and the DesignVar it holds that depends on the others;
// constant0 defaults to 0.0 and multiplier to 1.0. The terms are three fields each and two to a continuation line
// (fields 9 to 14, 17 to 22, ...). Every design variable is a DesignVar of its own part, which has its own ID space.
// The card belongs in the main Bulk Data and is ignored after a [model;SuperelementPart;n] with n above 0.
struct SuperelementDesignLinkCard
{
    base::EntityId id = 0;
    base::EntityId dependentSuperelementId = 0;
    base::EntityId dependentVarId = 0;
    double constant0 = 0.0;
    double multiplier = 1.0;
    std::vector<SuperelementDesignLinkTerm> terms;

    [[nodiscard]] bool operator==(const SuperelementDesignLinkCard&) const noexcept = default;
};

} // namespace oor::model
