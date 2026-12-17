#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <cstdint>
#include <optional>
#include <vector>

namespace oor::model
{

// The most factors a Through form may generate. The format sets no limit; a table of a million values is far beyond any
// flutter analysis, and the bound keeps a damaged factorCount from asking `aeroFlutterFactorsValues` for gigabytes.
inline constexpr std::int32_t MAX_FLUTTER_FACTOR_COUNT = 1'000'000;

// One AeroFlutterFactors card: a list of the density ratios, Mach numbers, reduced frequencies or velocities of a
// flutter analysis, that an AeroFlutter card names by its id. What the numbers mean is up to the field of the
// AeroFlutter that names the list.
//
// Record: AeroFlutterFactors;id;<factors: factor>
// The first form lists the factors, in the order the analysis runs them; no field is blank between two of them. The
// second form gives factorCount factors from factor1 to factorLast, spaced so that the one in the middle is factorMid:
// with factorMid halfway the spacing is even, with factorMid = 2 factor1 factorLast / (factor1 + factorLast) the
// reciprocals are evenly spaced. factorMid is blank to take the middle. The card keeps the form it was read in (a card
// read as Through is written as Through) and `aeroFlutterFactorsValues` gives the factors of either.
//
// A card has the factors, or the four members of the Through form, never both: `thru` says which, and the members of
// the other form stay at their zero (empty for factorMid). factorMid is not resolved when blank. The format replaces an
// factorMid that is not between factor1 and factorLast by their middle, so the blank is the same rule and stays right
// when factor1 or factorLast are edited.
struct AeroFlutterFactorsCard
{
    base::EntityId id = 0;
    std::vector<double> factors; // the first form: factor1, factor2, ... (empty in the Through form)
    bool isRange = false;        // the second form
    double factor1 = 0.0;
    double factorLast = 0.0;
    std::int32_t factorCount = 0;    // at least 1
    std::optional<double> factorMid; // blank when empty
};

} // namespace oor::model
