#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstdint>
#include <optional>
#include <string_view>

namespace oor::model
{

// option of an AeroSplineStripBlend: how the two splines are blended. The enumerators are numbered in the order of
// AERO_SPLINE_STRIP_BLEND_OPTION_WORDS.
enum class AeroSplineStripBlendOption : std::uint8_t
{
    WeightedAverage, // WeightedAverage (the default): the weights weight1 and 1 - weight1 apply everywhere
    Linear,          // Linear: linear blending functions of the distance to the reference grid
    Cubic            // Cubic: cubic blending functions
};

inline constexpr std::array<std::string_view, 3> AERO_SPLINE_STRIP_BLEND_OPTION_WORDS{"WeightedAverage", "Linear",
                                                                                      "Cubic"};

// One AeroSplineStripBlend card: a strip based blend of two splines, which the other splines name as their own (the
// blend has a spline ID of its own and may be blended again).
//
// Record: AeroSplineStripBlend;id;splineId1;splineId2;option;weight1;nodeId;depth1;depth2;directionX;directionY;
//     directionZ;frameId
// id is the number of the blended spline, in the category AeroSpline with AeroSurfaceSpline, AeroBeamSpline, their
// BoxList forms, AeroSplineEquation, AeroFiniteSurfaceSpline, AeroFiniteBeamSpline (the ID is unique per card type and
// a check compares the types). splineId1 and splineId2 name the two splines it blends; either may be a blend itself.
// option is WeightedAverage when blank. weight1 is the weight of the first spline, 0.5 when blank, greater than zero
// and at most 1.0 (the format
//  gives the weight of the second spline as 1 - weight1); only WeightedAverage uses it, the range is checked for every
//    option.
//
// With WeightedAverage the reference grid nodeId, the depths depth1 and depth2 and the direction vector (directionX,
// directionY, directionZ) are optional, so they stay blank (nodeId 0, std::nullopt); with Linear or Cubic the blending
// functions need them and the card refuses a blank one. nodeId is an aerodynamic grid (ReferenceTarget::AeroNode),
// depth1 and depth2 are positive, and the direction vector is given in the rectangular system frameId (0, the basic
// system, when blank): at least one of its components must be different from zero. A blank component is std::nullopt
// and is 0.0 where the vector is used.
struct AeroSplineStripBlendCard
{
    static constexpr double DEFAULT_WEIGHT = 0.5;

    base::EntityId id = 0;
    base::EntityId splineId1 = 0;
    base::EntityId splineId2 = 0;
    AeroSplineStripBlendOption option = AeroSplineStripBlendOption::WeightedAverage;
    double weight1 = DEFAULT_WEIGHT;
    base::EntityId nodeId = 0;
    std::optional<double> depth1;
    std::optional<double> depth2;
    std::optional<double> directionX;
    std::optional<double> directionY;
    std::optional<double> directionZ;
    base::EntityId frameId = 0;
};

} // namespace oor::model
