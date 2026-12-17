#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstdint>

namespace oor::model
{

// One DynamicLoadDelay card: time delays of a dynamic load on one or two degrees of freedom.
//
// Record: DynamicLoadDelay;id;point1;components1;delay1;point2;components2;delay2
// A card holds one or two delays: the second group is optional, point2 is 0 when it is absent (then components2 and
// delay2 are 0 too). components<i> is one component, 1 to 6 for a grid point and 0 for an extra or scalar point;
// delay<i> is the time delay, a real. The id is the set ID that the DynamicLoadDelay field of FreqResponseLoadRealImag,
// FreqResponseLoadAmplitudePhase, TransientTableLoad, TransientFormulaLoad and AcousticSourceLoad cards refers to.
struct DynamicLoadDelayCard
{
    base::EntityId id = 0;
    std::array<base::EntityId, 2> points{0, 0};
    std::array<std::int32_t, 2> components{0, 0};
    std::array<double, 2> delays{0.0, 0.0};

    [[nodiscard]] bool hasSecondGroup() const noexcept { return points[1] != 0; }
};

} // namespace oor::model
