#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <cstdint>
#include <vector>

namespace oor::model
{

// A run of equal time steps of a TransientTimeSteps card: stepCounts steps of timeStep, of which every
// outputInterval-th is output.
struct TransientTimeStepsInterval
{
    std::int32_t stepCount = 1;      // stepCounts
    double timeStep = 0.0;           // timeStep
    std::int32_t outputInterval = 1; // outputInterval
};

// One TransientTimeSteps card: the time steps of a linear transient analysis (selected by TransientTimeSteps in Case
// Control).
//
// Record: TransientTimeSteps;id;<intervals: stepCount;timeStep;outputInterval>
// Each interval is one line, from field 2 of the line (the first field of the first line is the id: the later lines
// leave field 1 blank, so interval k starts at field 2 + 8 k). The solution takes the intervals in the order written.
struct TransientTimeStepsCard
{
    base::EntityId id = 0;
    std::vector<TransientTimeStepsInterval> intervals;
};

} // namespace oor::model
