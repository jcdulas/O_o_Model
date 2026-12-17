#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <cstdint>

namespace oor::model
{

// One FreqLinearSteps card: excitation frequencies at equal steps.
//
// Record: FreqLinearSteps;id;frequency1;frequencyIncrement;incrementCount
// The frequencies are frequency1 + i * frequencyIncrement for i = 0 to incrementCount, in cycles per unit time. A blank
// frequency1 is 0.0 (the format gives no default but asks for a positive value, and a start at zero is common).
struct FreqLinearStepsCard
{
    base::EntityId id = 0;
    double frequency1 = 0.0;
    double frequencyIncrement = 0.0;
    std::int32_t incrementCount = 1; // the number of increments
};

} // namespace oor::model
