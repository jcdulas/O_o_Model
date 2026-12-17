#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <cstdint>

namespace oor::model
{

// How the excitation frequencies of a FreqBetweenModes card are spread between two modal frequencies.
enum class FrequencySpacing : std::uint8_t
{
    Linear, // Linear (the default)
    Log     // Logarithmic
};

// One FreqBetweenModes card: excitation frequencies between the modal frequencies of a range (modal frequency
// response).
//
// Record: FreqBetweenModes;id;frequency1;frequency2;kind;frequencyCount;clustering
// frequencyCount frequencies fall between each two consecutive modal frequencies of [frequency1, frequency2] (and
// between frequency1 and the first one, the last one and frequency2), spread linearly or logarithmically and drawn
// towards the ends of the subrange by clustering. A blank frequency2 is frequency1 (the format default): it is stored
// resolved and always written.
struct FreqBetweenModesCard
{
    base::EntityId id = 0;
    double frequency1 = 0.0;
    double frequency2 = 0.0;
    FrequencySpacing kind = FrequencySpacing::Linear;
    std::int32_t frequencyCount = 10;
    double clustering = 1.0;
};

} // namespace oor::model
