#pragma once

#include <cstddef>
#include <vector>

namespace oor::model
{

// The most Mach numbers, and the most reduced frequencies, one AeroMachFreqTable card holds: a line of eight fields
// each.
inline constexpr std::size_t AERO_MACH_FREQ_TABLE_MAX_VALUES = 8;

// One AeroMachFreqTable card: a table of Mach numbers and reduced frequencies at which the aerodynamic matrices are
// computed.
//
// Record: AeroMachFreqTable;machNumber1;machNumber2;machNumber3;machNumber4;machNumber5;machNumber6;machNumber7;
//     machNumber8;reducedFreq1;reducedFreq2;reducedFreq3;reducedFreq4;reducedFreq5;reducedFreq6;reducedFreq7;
//     reducedFreq8
// The card gives one to eight Mach numbers (fields 1 to 8) and one to eight reduced frequencies (fields 9 to 16, the
// continuation line, which is required), and the matrices are computed for every pair of a Mach number and a frequency.
// A blank field ends a list, so a Mach number of 0.0 has to be written (a value after a blank would be lost: it is
// refused). A model may have several cards; together they give all the pairs of each card. The Mach numbers are 0.0 or
// more and the frequencies above zero. That 1.0 is not supported except with an AeroStripPanel is a rule between
// cards, not checked here; so is the bound the number of boxes of a chord puts on the largest frequency.
struct AeroMachFreqTableCard
{
    std::vector<double> machs;       // machNumber1 to machNumber8
    std::vector<double> frequencies; // reducedFreq1 to reducedFreq8
};

} // namespace oor::model
