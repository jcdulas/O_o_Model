#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <string>
#include <vector>

namespace oor::model
{

// One term of a LoadCaseSubcaseLabel: the number of a subcase of a part, the part that holds it and the factor it is
// multiplied by.
struct LoadCaseSubcaseLabelItem
{
    double scale = 0.0;         // scaleFactors<i>, not zero
    base::EntityId subcase = 0; // subcases<i>: the subcase number given during the GENERATE or COMBINE run
    std::string partName;       // partNames<i>: up to 64 characters

    [[nodiscard]] bool operator==(const LoadCaseSubcaseLabelItem&) const noexcept = default;
};

// One LoadCaseSubcaseLabel card (PAA, the COMBINE and SOLVE steps of the partitioned analysis): a loading combination
// that adds up loads of the parts, found by the number of the SubcaseStart of the part that carries them.
//
// Record: LoadCaseSubcaseLabel;id;scaleFactor;<items: itemScaleFactor;subcase;partName>
// id is the load set that the Case Control StaticLoadSelection command selects (IdSpace::Group, category Load: the
// loads of other cards share the number). scaleFactor is the overall scale factor, as the scaleFactor of a
// LoadCombination card, and scaleFactors<i> scales one term; both are real numbers other than zero and have no default.
// subcases<i> is a subcase number of a part (nothing in this model defines it), so it is a plain positive integer that
// no reference names; partNames<i> is the name of a part, up to 64 characters with no blank (kept as written: case
// counts). The format says all the loads with the same id are combined, so two cards of the same id add up. A card has
// at least one item. The format prints the same description of the card as the LoadCaseNameLabel (load names of the
// Case Control), but its field list says subcases<i> is a subcase number: the card follows the list.
struct LoadCaseSubcaseLabelCard
{
    base::EntityId id = 0;
    double scale = 0.0; // scaleFactor
    std::vector<LoadCaseSubcaseLabelItem> items;

    [[nodiscard]] bool operator==(const LoadCaseSubcaseLabelCard&) const noexcept = default;
};

} // namespace oor::model
