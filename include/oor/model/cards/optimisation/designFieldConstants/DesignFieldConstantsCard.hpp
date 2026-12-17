#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <string>
#include <vector>

namespace oor::model
{

// One constant of a DesignFieldConstants: a label and the place in a card of the model the value is taken from.
struct DesignFieldConstantsEntry
{
    std::string label; // label<i>, up to 8 characters
    // targetCard<i>: the property, material or connectivity card, upper case ("ShellProp", "IsoMat", "Bar2")
    std::string cardName;
    base::EntityId targetId = 0; // targetId<i>: its ID
    std::string field; // fieldName<i>: the name of the field, as the format spells it on the card ("T", "E", "X1")

    [[nodiscard]] bool operator==(const DesignFieldConstantsEntry&) const noexcept = default;
};

// One DesignFieldConstants card: constants that are the value of a field of a property, a material or a connection of
// the analysis model (taken before the design variables change it).
//
// Record: DesignFieldConstants;<entries: label;targetCard;targetId;fieldName>
// An entry whose four fields are blank is skipped. The label is unique over the DesignConstants and
// DesignFieldConstants cards.
struct DesignFieldConstantsCard
{
    std::vector<DesignFieldConstantsEntry> entries; // at least one
};

} // namespace oor::model
