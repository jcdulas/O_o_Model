#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <string>
#include <vector>

namespace oor::model
{

// One constant of a DesignConstants: a label and a real value, or a label and the number of a TableDynamic that gives
// the value as a function of frequency or time (a value<i> that is an integer points to a table).
struct DesignConstantsEntry
{
    std::string label;  // up to 8 characters; the equations and responses find a constant by it, ignoring the case
    double value = 0.0; // when `table` is 0
    base::EntityId table = 0; // the TableDynamic when the value was written as an integer

    [[nodiscard]] bool operator==(const DesignConstantsEntry&) const noexcept = default;
};

// One DesignConstants card: named real constants for the equations of the design relations and responses. A deck may
// have several DesignConstants cards.
//
// Record: DesignConstants;<entries: label;constantValue>
// A pair with both fields blank is skipped (the format allows blank pairs at the end of a line).
struct DesignConstantsCard
{
    std::vector<DesignConstantsEntry> entries; // at least one
};

} // namespace oor::model
