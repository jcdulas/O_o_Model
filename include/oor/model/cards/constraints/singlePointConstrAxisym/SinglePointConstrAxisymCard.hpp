#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <cstdint>

namespace oor::model
{

// One SinglePointConstrAxisym card: a single point constraint or an enforced displacement of a conical shell
// coordinate.
//
// Record: SinglePointConstrAxisym;id;ringId;harmonicId;components;enforcedValue
// ringId is an AxisymConeRing point and harmonicId a harmonic number (the format says harmonicId > 0; harmonic 0 is
// accepted). components holds the digits 1 to 6 of the constrained components as one number; enforcedValue is the
// enforced displacement (required). id is selected by the SinglePointConstr Case Control command.
struct SinglePointConstrAxisymCard
{
    base::EntityId id = 0;
    base::EntityId ringId = 0;
    std::int32_t harmonic = 0; // harmonicId
    std::int32_t components = 0;
    double enforced = 0.0; // enforcedValue
};

} // namespace oor::model
