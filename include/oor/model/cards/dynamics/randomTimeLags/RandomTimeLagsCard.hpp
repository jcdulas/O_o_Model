#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <cstdint>

namespace oor::model
{

// One RandomTimeLags card: the time lags of the autocorrelation function of a random analysis (selected by
// RandomAnalysisSelection in Case Control, with the RandomSpectralDensity cards of the same set ID).
//
// Record: RandomTimeLags;id;count;startTime;maximumTime
// There are count intervals between the lags startTime and maximumTime: T(i) = startTime + (maximumTime - startTime) (i
// - 1) / count, for i = 1 to count + 2.
struct RandomTimeLagsCard
{
    base::EntityId id = 0;
    std::int32_t count = 1;   // the number of time lag intervals
    double startTime = 0.0;   // the starting time lag
    double maximumTime = 0.0; // the maximum time lag
};

} // namespace oor::model
