#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <cstdint>

namespace oor::model
{

// One NonlinearHarmonicFreqSteps card: the forcing frequencies of a nonlinear harmonic response at equal steps.
//
// Record: NonlinearHarmonicFreqSteps;id;startFreq;freqStep;stepCount
// The first frequency is startFreq; the others follow it by steps of freqStep, up (freqStep > 0) or down (freqStep <
// 0), stepCount times. The frequencies are in cycles per unit time.
struct NonlinearHarmonicFreqStepsCard
{
    base::EntityId id = 0; // the NonlinearHarmonicFreqList field of a NonlinearHarmonicParams names it
    double startFreq = 0.0;
    double freqStep = 0.0;
    std::int32_t stepCount = 1; // the number of increments or decrements
};

} // namespace oor::model
