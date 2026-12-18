#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstdint>
#include <string_view>

namespace oor::model
{

// option of an AeroSplineCurveBlend: the blending functions of the distance to the reference curve. The enumerators are
// numbered in the order of AERO_SPLINE_CURVE_BLEND_OPTION_WORDS. The card has no weighted average (that is
// AeroSplineStripBlend) and its default is the linear one.
enum class AeroSplineCurveBlendOption : std::uint8_t
{
    Linear, // Linear (the default)
    Cubic   // Cubic
};

inline constexpr std::array<std::string_view, 2> AERO_SPLINE_CURVE_BLEND_OPTION_WORDS{"Linear", "Cubic"};

// One AeroSplineCurveBlend card: a curve based blend of two splines. The reference curve is a polygon through the
// aerodynamic grid points of an AeroBoxList (the order is arbitrary and the points may coincide), and the depths say
// how far from the curve each spline counts.
//
// Record: AeroSplineCurveBlend;id;splineId1;splineId2;option;aeroBoxListId;depth1;depth2
// id is the number of the blended spline, in the category AeroSpline with AeroSurfaceSpline, AeroBeamSpline, their
// BoxList forms, AeroSplineEquation, AeroFiniteSurfaceSpline, AeroFiniteBeamSpline (unique per card type, a check
// compares the types). splineId1 and splineId2 name the two splines it blends; either may be a blend itself. option is
// Linear when blank. aeroBoxListId (ReferenceTarget::AeroList) lists the points of the curve. depth1 and depth2 are
// positive and have no default, so a blank one is an error.
struct AeroSplineCurveBlendCard
{
    base::EntityId id = 0;
    base::EntityId splineId1 = 0;
    base::EntityId splineId2 = 0;
    AeroSplineCurveBlendOption option = AeroSplineCurveBlendOption::Linear;
    base::EntityId aeroBoxListId = 0;
    double depth1 = 0.0;
    double depth2 = 0.0;
};

} // namespace oor::model
