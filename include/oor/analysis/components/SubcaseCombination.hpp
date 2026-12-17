#pragma once

#include "oor/model/control/case_control/CaseControl.hpp"

#include <cstddef>
#include <vector>

namespace oor::analysis
{

// One subcase a combination subcase adds, with its coefficient.
struct CombinationTerm
{
    std::size_t subcaseIndex = 0; // the position of the subcase in the list given to SubcaseCombination::termsOf
    double coefficient = 0.0;
};

// What a combination subcase (SubcaseCombination, SymmetryCombination) adds up, as the solver reads its coefficients.
//
// SubcaseCombination with SubcaseCombinationFactors: the plain subcases (SubcaseStart) before it, in order. Rn applies
// to the most recently appearing subcase, R(n-1) to the one before, and so on: a list shorter than the subcases is
// aligned on the last ones, and the earlier ones take 0 (a SubcaseCombination 40 with one coefficient, after
// SubcaseStart 20 and SubcaseCombination 30, combines SubcaseStart 20, the last plain one: the SubcaseCombination 30
// between them is not counted). Leading coefficients beyond the first subcase have no subcase and are ignored.
// SubcaseCombination with SubcaseCombinationFactors1 = S0, S1, SUB1, S2, SUB2, ...: the subcases named, each with S0
// times its own factor, in the order of the list (format SubcaseCombinationFactors1; a SubcaseCombinationFactors1 takes
// precedence over a SubcaseCombinationFactors, which the format forbids with it). A named subcase that is not a plain
// subcase before the SubcaseCombination is left out. SymmetryCombination with SymmetryCombinationFactors: the SYM
// subcases before it, aligned on the last ones as for SubcaseCombinationFactors (SymmetryCombinationFactors: the
// coefficients of the previously occurring SYM subcases); every coefficient is 1.0 when there is no
// SymmetryCombinationFactors. A SubcaseCombination with neither list gives its subcases the coefficient 0.
class SubcaseCombination
{
public:
    // The terms of `subcases[index]` (the analysis subcases in file order); empty for a section that is not a
    // combination.
    [[nodiscard]] static std::vector<CombinationTerm> termsOf(const std::vector<const model::Subcase*>& subcases,
                                                              std::size_t index);
};

} // namespace oor::analysis
