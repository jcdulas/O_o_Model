#pragma once

#include "oor/base/ids/EntityId.hpp"

namespace oor::model
{

// One NonlinearBushingLoad3D card: a three-dimensional nonlinear load between two coincident grid points, the force
// being a function of their relative displacement and velocity and of the rotor speed (a nonlinear load of the rotor
// dynamics, selected with NonlinearLoadSelection = setId like the nonlinear load cards and the NonlinearRadialGap).
//
// Record: NonlinearBushingLoad3D;setId;nodeA;nodeB;loadId1;loadId2
// setId is the nonlinear load set (several cards may share it, each with its own pair of grid points). nodeA is the
// inner grid point and nodeB the outer one; both are required, and they are different points (the format says they must
// be coincident, have parallel displacement systems and all six degrees of freedom in the D-set, which are rules of the
// model that the card does not look at). loadId1 is the NonlinearBushingForceTables that gives the force against the
// deflection, loadId2 the NonlinearBushingForceTables for the force against the velocity; both are required, and
// several cards may name the same NonlinearBushingForceTables. Field 4 is a blank cell of the grid.
struct NonlinearBushingLoad3DCard
{
    base::EntityId setId = 0;   // the nonlinear load set
    base::EntityId nodeA = 0;   // the inner grid point
    base::EntityId nodeB = 0;   // the outer grid point
    base::EntityId loadId1 = 0; // the NonlinearBushingForceTables of the force against the deflection (loadId1)
    base::EntityId loadId2 = 0; // the NonlinearBushingForceTables of the force against the velocity (loadId2)
};

} // namespace oor::model
