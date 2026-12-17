#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstdint>

namespace oor::model
{

// One DynamicLoadScale card: scale (area) factors of a load on one or two degrees of freedom.
//
// Record: DynamicLoadScale;id;point1;components1;scaleFactor1;point2;components2;scaleFactor2
// A card holds one or two scale factors: the second group is optional, point2 is 0 when it is absent (then components2
// and scaleFactor2 are 0 too). components<i> is one component, 1 to 6 for a grid point and 0 for an extra or scalar
// point; scaleFactor<i> is the scale factor. The id is the set ID that the excitationId of FreqResponseLoadRealImag or
// FreqResponseLoadAmplitudePhase and TransientTableLoad or TransientFormulaLoad cards refers to.
struct DynamicLoadScaleCard
{
    base::EntityId id = 0;
    std::array<base::EntityId, 2> points{0, 0};
    std::array<std::int32_t, 2> components{0, 0};
    std::array<double, 2> scaleFactors{0.0, 0.0};

    [[nodiscard]] bool hasSecondGroup() const noexcept { return points[1] != 0; }
};

} // namespace oor::model
