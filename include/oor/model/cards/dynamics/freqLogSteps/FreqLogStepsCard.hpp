#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <cstdint>

namespace oor::model
{

// One FreqLogSteps card: excitation frequencies at equal logarithmic steps.
//
// Record: FreqLogSteps;id;frequency1;frequency2;intervalCount
// The frequencies are frequency1 * exp(i * d) for i = 0 to intervalCount, with d = ln(frequency2 / frequency1) /
// intervalCount, in cycles per unit time.
struct FreqLogStepsCard
{
    base::EntityId id = 0;
    double frequency1 = 0.0;        // the first frequency
    double frequency2 = 0.0;        // the last frequency
    std::int32_t intervalCount = 1; // the number of logarithmic intervals
};

} // namespace oor::model
