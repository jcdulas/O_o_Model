#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <cstdint>

namespace oor::model
{

// One AxisymFluidRingNode card: a grid point on a fluid ring (AxisymFluidRing) of an axisymmetric model.
//
// Record: AxisymFluidRingNode;id;phiAngle;displacementFrameId;permanentConstraints;fluidPointId
//
// The ID shares the node ID space with the Node cards and the scalar points.
struct AxisymFluidRingNodeCard
{
    base::EntityId id = 0;
    double phiAngle = 0.0;                  // azimuthal position of the fluid, in degrees
    base::EntityId displacementFrameId = 0; // coordinate system of the displacements (0 = basic)
    std::int32_t permanentConstraints = 0;  // permanent single-point constraints, as digits 1..6 (0 = none)
    base::EntityId fluidPointId = 0;        // the AxisymFluidRing entry this point is on
};

} // namespace oor::model
