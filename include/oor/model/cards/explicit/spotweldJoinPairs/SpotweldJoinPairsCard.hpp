#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstdint>
#include <optional>
#include <string_view>

namespace oor::model
{

// The failure criterion of a SpotweldJoinPairs (the failureKind field). The format lists the spotweld only. The
// enumerator is numbered in the order of SPOTWELD_FAILURE_WORDS.
enum class SpotweldJoinPairsFailure : std::uint8_t
{
    Spotweld
};
inline constexpr std::array<std::string_view, 1> SPOTWELD_FAILURE_WORDS{"SpotWeld"};

// The multiplePairs field of a SpotweldJoinPairs: whether the grid points of the ContactNodeRegion are already given as
// a sequence of pairs (Yes), or the solver makes a pair of every two points that lie within the tolerance (No). The
// enumerators are numbered in the order of SPOTWELD_MULTIPLE_PAIRS_WORDS.
enum class SpotweldJoinPairsPairs : std::uint8_t
{
    Given,
    Matched
};
inline constexpr std::array<std::string_view, 2> SPOTWELD_MULTIPLE_PAIRS_WORDS{"Yes", "No"};

// One SpotweldJoinPairs card (SOL 700): pairs of grid points of one-dimensional or shell elements that are joined (a
// spotweld) until the failure criterion of the pair is met. No other entry of the format has this name.
//
// Record: SpotweldJoinPairs;id;nodeSetId;tolerance;failureKind;tensileFailureForce;shearFailureForce;multiplePairs;
//     failureTime
// value in a blank cell. id numbers the join and nodeSetId is the ContactNodeRegion that lists the grid points.
// tolerance (greater than zero, 1.E-4 when blank) is the distance within which two points make a pair; the solver uses
// it only with multiplePairs = No. failureKind is SpotWeld when blank. tensileFailureForce and shearFailureForce are
// the failure forces in tension and in shear (greater than zero): a blank one means that the pair never fails that way.
// multiplePairs is Yes when blank. failureTime is the failure time of the constraint, 1.0E20 when blank (it never fails
// by time).
struct SpotweldJoinPairsCard
{
    static constexpr double DEFAULT_TOLERANCE = 1.0E-4;
    static constexpr double DEFAULT_FAILURE_TIME = 1.0E20;

    base::EntityId id = 0;        // unique among the SpotweldJoinPairs cards
    base::EntityId nodeSetId = 0; // the ContactNodeRegion of the grid points
    double tolerance = DEFAULT_TOLERANCE;
    SpotweldJoinPairsFailure type = SpotweldJoinPairsFailure::Spotweld;
    std::optional<double> tensileFailureForce; // failure force in tension, none when blank
    std::optional<double> shearFailureForce;   // failure force in shear, none when blank
    SpotweldJoinPairsPairs multiplePairs = SpotweldJoinPairsPairs::Given;
    double failureTime = DEFAULT_FAILURE_TIME;
};

} // namespace oor::model
