#pragma once

#include <cstdint>
#include <string>

namespace oor::model
{

// One DesignConstrScreen card: the screening of the constraints of one response type, to the most critical ones.
//
// Record: DesignConstrScreen;responseKind;threshold;maxRetained
// responseKind is a response type of the DesignRespStructural cards (Displacement, Stress, Frequency, ...), Equation
// for the constraints of DesignRespCombined cards, DesignRespUserRoutine for those of DesignRespUserRoutine cards, or
// All for every type (then the other DesignConstrScreen cards are ignored). A constraint is kept only if it is above
// the truncation threshold, and at most maxRetained constraints are kept for each region of each load case.
struct DesignConstrScreenCard
{
    static constexpr double DEFAULT_THRESHOLD = -0.5;
    static constexpr std::int32_t DEFAULT_MAX_RETAINED = 20;

    std::string responseKind; // upper case
    double threshold = DEFAULT_THRESHOLD;
    std::int32_t maxRetained = DEFAULT_MAX_RETAINED; // > 0
};

} // namespace oor::model
