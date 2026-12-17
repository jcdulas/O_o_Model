#pragma once

#include "oor/model/cards/optimisation/DesignValue.hpp"

#include <string>
#include <vector>

namespace oor::model
{

// A parameter of a DesignOptimParams card and its value.
struct DesignOptimParamsEntry
{
    std::string name;  // upper case
    DesignValue value; // an integer, a real or a word, as the deck wrote it

    [[nodiscard]] bool operator==(const DesignOptimParamsEntry&) const noexcept = default;
};

// One DesignOptimParams card: values for the parameters of the design optimisation that override their defaults
// (`DesignOptimParamsCatalogue.hpp`: the kind and the default of each).
//
// Record: DesignOptimParams;<parameters: parameterName;parameterValue>
// Only one DesignOptimParams card is allowed (the check `design.designOptimParams-repeated`). A name the table does not
// list is kept, as a Parameter of an unknown name is; a value of another kind than the table says is kept too and
// reported by the check `design.designOptimParams-kind`. A pair with both fields blank is skipped.
struct DesignOptimParamsCard
{
    std::vector<DesignOptimParamsEntry> entries; // at least one
};

} // namespace oor::model
