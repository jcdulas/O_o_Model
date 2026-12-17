#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <cstdint>

namespace oor::model
{

// One FreqSpreadAroundModes card: a spread of frequencies around each modal frequency of a range (modal frequency
// response).
//
// Record: FreqSpreadAroundModes;id;frequency1;frequency2;frequencySpread;frequencyCount
// Every modal frequency fN in [frequency1, frequency2] gets frequencyCount evenly spaced excitation frequencies between
// (1 - frequencySpread) fN and (1 + frequencySpread) fN.
struct FreqSpreadAroundModesCard
{
    base::EntityId id = 0;
    double frequency1 = 0.0;       // the lower bound of the range, in cycles per unit time
    double frequency2 = 1.0E20;    // the upper bound
    double frequencySpread = 0.10; // the fractional spread on each side of a modal frequency
    std::int32_t frequencyCount = 3;
};

} // namespace oor::model
