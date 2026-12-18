#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <string>
#include <vector>

namespace oor::model
{

// One term of a LoadCaseIdLabel: a load that the Case Control StaticLoadSelection or
// SuperelementLoadCombinationSelection command of a part gave a number (loadIds<i>), the part that holds it and the
// factor it is multiplied by.
struct LoadCaseIdLabelItem
{
    double scale = 0.0; // scaleFactors<i>, not zero
    base::EntityId loadCombinationId =
        // loadIds<i>: the number given during GENERATE by a StaticLoadSelection or
        // SuperelementLoadCombinationSelection command of the part
        0;
    std::string partName; // partNames<i>: up to 64 characters

    [[nodiscard]] bool operator==(const LoadCaseIdLabelItem&) const noexcept = default;
};

// One LoadCaseIdLabel card (PAA, the COMBINE and SOLVE steps of the partitioned analysis): a loading combination that
// adds up loads of the parts, found by the load ID that each SubcaseStart of a part was generated with.
//
// Record: LoadCaseIdLabel;id;scaleFactor;<items: itemScaleFactor;loadId;partName>
// id is the load set that the Case Control StaticLoadSelection command selects (IdSpace::Group, category Load: the
// loads of other cards share the number). scaleFactor is the overall scale factor, as the scaleFactor of a
// LoadCombination card, and scaleFactors<i> scales one term; both are real numbers other than zero and have no default.
// loadIds<i> is a number of the parts (nothing in this model defines it), so it is a plain ID that no reference names;
// partNames<i> is a name of up to 64 characters, with no blank (the name of a part of the PAA run, kept as written:
// case counts). The format says all the loads with the same id are combined, so two cards of the same id add up (it is
// one number space with the other loads). A card has at least one item.
struct LoadCaseIdLabelCard
{
    base::EntityId id = 0;
    double scale = 0.0; // scaleFactor
    std::vector<LoadCaseIdLabelItem> items;

    [[nodiscard]] bool operator==(const LoadCaseIdLabelCard&) const noexcept = default;
};

} // namespace oor::model
