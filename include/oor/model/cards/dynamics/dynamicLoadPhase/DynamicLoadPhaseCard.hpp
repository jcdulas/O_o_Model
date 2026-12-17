#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstdint>

namespace oor::model
{

// One DynamicLoadPhase card: phase leads of a dynamic load on one or two degrees of freedom.
//
// Record: DynamicLoadPhase;id;point1;components1;phaseAngle1;point2;components2;phaseAngle2
// A card holds one or two phase leads: the second group is optional, point2 is 0 when it is absent (then components2
// and phaseAngle2 are 0 too). components<i> is one component, 1 to 6 for a grid point and 0 for an extra or scalar
// point; phaseAngle<i> is the phase lead in degrees. The id is the set ID that the DynamicLoadPhase field of
// FreqResponseLoadRealImag, FreqResponseLoadAmplitudePhase and AcousticSourceLoad cards refers to.
struct DynamicLoadPhaseCard
{
    base::EntityId id = 0;
    std::array<base::EntityId, 2> points{0, 0};
    std::array<std::int32_t, 2> components{0, 0};
    std::array<double, 2> phaseAngles{0.0, 0.0};

    [[nodiscard]] bool hasSecondGroup() const noexcept { return points[1] != 0; }
};

} // namespace oor::model
