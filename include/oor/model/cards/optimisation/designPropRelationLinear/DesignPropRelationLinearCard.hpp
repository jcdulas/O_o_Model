#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/optimisation/DesignField.hpp"
#include "oor/model/cards/optimisation/DesignTerms.hpp"

#include <optional>
#include <string>
#include <vector>

namespace oor::model
{

// One DesignPropRelationLinear card: a field of a property as a linear function of design variables.
//
// Record: DesignPropRelationLinear;id;kind;propId;fieldName;minValue;maxValue;constant0;<terms: designVarId;
//     coefficient>
//   property field = constant0 + sum of coefficients<i> * (design variable designVarIds<i>)
//
// kind is the name of the property card (BarProp, ShellProp, ...), or GPLY for a ply of the laminates, in which case
// propId is a global ply ID and not a property. fieldName/FID says which field (`DesignField`). minValue, the lowest
// value the field may take, is blank when the default depends on the field (1.0E-15 for a field that can only be
// positive, else -1.0E35: the format gives the rule and the library has no table of the fields of the property cards),
// so it is not resolved here; maxValue is 1.0E20 when blank. The first coefficient may be the word PropertyValue, which
// takes it from the value the property holds in the deck.
struct DesignPropRelationLinearCard
{
    static constexpr double NO_UPPER_LIMIT = 1.0e20;

    // unique among the DesignPropRelationLinear cards (a DesignRespCombined names the two kinds in lists of their own)
    base::EntityId id = 0;
    std::string kind;          // upper case
    base::EntityId propId = 0; // the property (a global ply ID when kind is GPLY)
    DesignField field;
    std::optional<double> minValue;
    double maxValue = NO_UPPER_LIMIT;
    double constant0 = 0.0;
    std::vector<DesignTerm> terms; // at least one; the first coefficient is PropertyValue when `fromProperty`
    bool fromProperty = false;
};

} // namespace oor::model
