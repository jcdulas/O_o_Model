#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <string>

namespace oor::model
{

// One NonlinearRadialGap card: a nonlinear radial (circular) gap between two coincident grid points, a nonlinear load
// of the transient and nonlinear harmonic response (selected with NonlinearLoadSelection = setId, like the nonlinear
// load cards).
//
// Record: NonlinearRadialGap;setId;nodeA;nodeB;plane;stiffnessTableId;clearanceTableId;frictionTableId;radius;
//     smoothing;smoothingValue
// nodeA is the inner grid point (the shaft), nodeB the outer one (the housing). stiffnessTableId is a table of gap
// stiffness against time or frequency when positive, and (minus) a table of gap force against penetration when
// negative. The second line is there only with the keyword smoothing, which asks for the smoothing function (SOL 128).
struct NonlinearRadialGapCard
{
    base::EntityId setId = 0;      // the nonlinear load set (several NonlinearRadialGap cards may share it)
    base::EntityId nodeA = 0;      // the inner grid point
    base::EntityId nodeB = 0;      // the outer grid point
    std::string plane = "PlaneXy"; // PlaneXy, PlaneYz or PlaneZx, in the displacement systems of nodeA and nodeB
    base::EntityId stiffnessTableId = 0; // the table of the gap stiffness (TableDynamic, TableDynamicTwoVariables);
                                         // negative for force against penetration
    base::EntityId clearanceTableId = 0; // the table of the gap clearance
    base::EntityId frictionTableId = 0;  // the table of the friction coefficient
    double radius = 0.0;                 // the shaft radius (used for the friction torque)
    bool smoothing = false;              // the smoothing keyword: use the smoothing function
    double smoothingValue = 1.0E6;       // the value of the smoothing function
};

} // namespace oor::model
