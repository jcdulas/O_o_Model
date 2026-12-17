#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <vector>

namespace oor::model
{

// One NonlinearHarmonicFreqList card: the forcing frequencies of a nonlinear harmonic response, listed one by one.
//
// Record: NonlinearHarmonicFreqList;id;<frequencies: frequency>
// The frequencies are in cycles per unit time, in any order (the order is the order of the analysis, which carries the
// solution of one frequency over to the next). They follow from field 2 over as many continuation lines as needed.
struct NonlinearHarmonicFreqListCard
{
    base::EntityId id = 0; // the NonlinearHarmonicFreqList field of a NonlinearHarmonicParams names it
    std::vector<double> frequencies;
};

} // namespace oor::model
