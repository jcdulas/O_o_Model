#pragma once

#include "oor/base/ids/EntityId.hpp"

namespace oor::model
{

// One PlanePropNonlinear card: the property of a fully nonlinear plane strain, plane stress or axisymmetric element.
//
// Record: PlanePropNonlinear;id;matId;frameId;stressLocation
//
// frameId is the coordinate system that gives the plane of deformation (0, the default, is the basic system). A
// negative frameId selects an axes combination for axisymmetric elements and refers to no system. stressLocation is the
// location of the stress and strain output, Node (the default) or Gauss.
struct PlanePropNonlinearCard
{
    base::EntityId id = 0;
    base::EntityId matId = 0;
    base::EntityId frameId = 0;
    bool gaussOutput = false; // stressLocation = Gauss (true) or Node (false)
};

} // namespace oor::model
