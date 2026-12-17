#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/optimisation/DesignTerms.hpp"

#include <optional>
#include <string>
#include <vector>

namespace oor::model
{

// One DesignMatRelationLinear card: a field of a material as a linear function of design variables.
//
// Record: DesignMatRelationLinear;id;kind;matId;fieldName;minValue;maxValue;constant0;<terms: designVarId;
//     coefficient>
//   material field = constant0 + sum of coefficients<i> * (design variable designVarIds<i>)
//
// kind is the name of the material card (IsoMat, AnisoMat2D, OrthoMat2D, ...); fieldName is the name the material card
// gives the field in the format ("youngsModulus", "shearModulus", "density", "thermalExpansion"). minValue, the lowest
// value the field may take, is blank when the default depends on the field (1.0E-15 for a field that can only be
// positive, else -1.0E35: the format
//  gives the rule and the library has no table of the fields of these cards), so it is not resolved here;
// maxValue is 1.0E20 when blank. The first coefficient may be the word PropertyValue, which takes it from the value the
// field holds in the deck.
struct DesignMatRelationLinearCard
{
    static constexpr double NO_UPPER_LIMIT = 1.0e20;

    base::EntityId id = 0;    // unique among the DesignMatRelationLinear cards
    std::string kind;         // upper case
    base::EntityId matId = 0; // a material
    std::string name;         // fieldName, upper case
    std::optional<double> minValue;
    double maxValue = NO_UPPER_LIMIT;
    double constant0 = 0.0;
    std::vector<DesignTerm> terms; // at least one; the first coefficient is PropertyValue when `fromProperty`
    bool fromProperty = false;
};

} // namespace oor::model
