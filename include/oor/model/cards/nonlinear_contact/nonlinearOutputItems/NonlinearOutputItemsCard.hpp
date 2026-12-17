#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <string>
#include <vector>

namespace oor::model
{

// One NonlinearOutputItems card: the additional nonlinear output quantities of SOL 400 (selected by the
// NonlinearOutputItems keyword of the NonlinearStressOutput Case Control command).
//
// Record: NonlinearOutputItems;id;<outputItems: outputItem>
// The output requests are words (CauchyStress, CauchyTotalStrain, TotalTemperature, FailureIndex1, ...), in any order
// and any place: the fields between them may be blank. After the keyword stateVariableList come the names of the user
// state variables to output. The words of the format differ from one release to the next and an item that the element
// cannot give is ignored, so the card keeps any name.
struct NonlinearOutputItemsCard
{
    base::EntityId id = 0;                   // the NonlinearOutputItems keyword of NonlinearStressOutput names it
    std::vector<std::string> outputs;        // outputItem1, outputItem2, ... in upper case
    std::vector<std::string> stateVariables; // stateVariables names after stateVariableList, in upper case (the keyword
                                             // is written when there are some)
};

} // namespace oor::model
