#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>

namespace oor::model
{

// One DesignNodeMove card: how a design variable moves a grid point.
//
// Record: DesignNodeMove;designVarId;nodeId;frameId;coefficient;directionX;directionY;directionZ
// The grid point moves by coefficient * (X - X0) * N, where X is the design variable, X0 its initial value and N the
// vector (directionX, directionY, directionZ) in the coordinate system frameId (blank or 0: the basic system); at least
// one component is not zero. Several DesignNodeMove cards may name the same grid point or the same design variable: the
// movements add. The card has no ID. coefficient is 0.0 when blank.
struct DesignNodeMoveCard
{
    base::EntityId designVarId = 0;
    base::EntityId nodeId = 0;
    base::EntityId frameId = 0;
    double coefficient = 0.0;
    std::array<double, 3> direction = {};
};

} // namespace oor::model
