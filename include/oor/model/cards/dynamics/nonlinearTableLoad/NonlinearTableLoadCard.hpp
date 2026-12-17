#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <cstdint>

namespace oor::model
{

// One NonlinearTableLoad card: a nonlinear load that is a tabular function of a displacement or a velocity (selected
// by the Case Control command NonlinearLoadSelection).
//
// Record: NonlinearTableLoad;id;nodeI;componentsI;scaleFactor;nodeJ;componentsJ;tableId
// The load at point nodeI, component componentsI, is scaleFactor times the table tableId of the displacement of point
// nodeJ, component componentsJ (a velocity when componentsJ is 10 more than the component: 11 to 16 for a grid point,
// 10 for a scalar or extra point). componentsI and componentsJ are 0 (blank) for a scalar or extra point.
struct NonlinearTableLoadCard
{
    base::EntityId id = 0;
    base::EntityId nodeI = 0;
    std::int32_t componentsI = 0;
    double scaleFactor = 0.0;
    base::EntityId nodeJ = 0;
    std::int32_t componentsJ = 0;
    base::EntityId tableId = 0; // a TableDynamic
};

} // namespace oor::model
