#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <string>
#include <vector>

namespace oor::model
{

// One term of a LoadCaseNameLabel: the name of a load of a part (the loadNames that the Case Control of the part gave
// it), the part that holds it and the factor it is multiplied by.
struct LoadCaseNameLabelItem
{
    double scale = 0.0;   // scaleFactors<i>, not zero
    std::string loadName; // loadNames<i>: the name of the load in the part, up to 64 characters
    std::string partName; // partNames<i>: the name of the part, up to 64 characters

    [[nodiscard]] bool operator==(const LoadCaseNameLabelItem&) const noexcept = default;
};

// One LoadCaseNameLabel card (PAA, the COMBINE and SOLVE steps of the partitioned analysis): a loading combination that
// adds up loads of the parts, found by the loadNames of the Case Control of each part.
//
// Record: LoadCaseNameLabel;id;scaleFactor;<items: itemScaleFactor;loadName;partName>
// id is the load set that the Case Control StaticLoadSelection command selects (IdSpace::Group, category Load: the
// loads of other cards share the number). scaleFactor is the overall scale factor, as the scaleFactor of a
// LoadCombination card, and scaleFactors<i> scales one term; both are real numbers other than zero and have no default.
// loadNames<i> and partNames<i> are names of up to 64 characters with no blank, the names that the parts were given
// (nothing in this model defines them, so no reference names them); they are kept as written: case counts. The format
// says all the loads with the same id are combined, so two cards of the same id add up. A card has at least one item.
struct LoadCaseNameLabelCard
{
    base::EntityId id = 0;
    double scale = 0.0; // scaleFactor
    std::vector<LoadCaseNameLabelItem> items;

    [[nodiscard]] bool operator==(const LoadCaseNameLabelCard&) const noexcept = default;
};

} // namespace oor::model
