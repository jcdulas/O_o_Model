#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <cstdint>

namespace oor::model
{

// One NonlinearNegativePowerLoad card: a nonlinear load that is a negative variable raised to a power (selected by the
// Case Control command NonlinearLoadSelection).
//
// Record: NonlinearNegativePowerLoad;id;nodeI;componentsI;scaleFactor;nodeJ;componentsJ;exponent
// The load at point nodeI, component componentsI, is minus scaleFactor times (-X) raised to the power A for X < 0 and 0
// otherwise, where X is the displacement of point nodeJ, component componentsJ (a velocity when componentsJ is 10 more
// than the component: 11 to 16 for a grid point, 10 for a scalar or extra point). componentsI and componentsJ are 0
// (blank) for a scalar or extra point. NonlinearPositivePowerLoad is the positive range.
struct NonlinearNegativePowerLoadCard
{
    base::EntityId id = 0;
    base::EntityId nodeI = 0;
    std::int32_t componentsI = 0;
    double scaleFactor = 0.0;
    base::EntityId nodeJ = 0;
    std::int32_t componentsJ = 0;
    double exponent = 0.0; // the exponent
};

} // namespace oor::model
