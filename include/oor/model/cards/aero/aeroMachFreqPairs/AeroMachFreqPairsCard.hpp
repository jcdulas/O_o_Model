#pragma once

#include <cstddef>
#include <vector>

namespace oor::model
{

// The most pairs one AeroMachFreqPairs card holds: four of a Mach number and a reduced frequency in its eight fields.
inline constexpr std::size_t AERO_MACH_FREQ_PAIRS_MAX_PAIRS = 4;

// One pair of an AeroMachFreqPairs card: the aerodynamic matrices are computed at this Mach number and this reduced
// frequency.
struct AeroMachFreqPairsPair
{
    double mach = 0.0;      // 0.0 or more
    double frequency = 0.0; // above zero

    [[nodiscard]] bool operator==(const AeroMachFreqPairsPair&) const noexcept = default;
};

// One AeroMachFreqPairs card: a list of Mach number and reduced frequency pairs for the aerodynamic matrices.
//
// Record: AeroMachFreqPairs;machNumber1;reducedFreq1;machNumber2;reducedFreq2;machNumber3;reducedFreq3;machNumber4;
//     reducedFreq4
// Unlike AeroMachFreqTable, which takes every combination of its two lists, the card gives the pairs themselves. It
// holds one to four of them in a single line (no continuation is allowed) and a model may have several cards. The
// solver skips a pair whose two fields are blank in the middle of the line; the card keeps only the pairs that are
// given, so a card written back has them packed from the first field, and a pair with one field blank is refused. The
// Mach numbers are 0.0 or more and the frequencies above zero. That machNumber = 1.0 is not supported except with an
// AeroStripPanel is a rule between cards, not checked here.
struct AeroMachFreqPairsCard
{
    std::vector<AeroMachFreqPairsPair> pairs;
};

} // namespace oor::model
