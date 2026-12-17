#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <optional>
#include <string>

namespace oor::model
{

// One FluidVirtualMass card: the properties of an incompressible fluid volume, for the virtual mass matrix.
//
// Record: FluidVirtualMass;id;frameId;freeSurfaceZ;density;oneSideElemListId;bothSidesElemListId;planeSymmetry1;
//     planeSymmetry2;characteristicLength;exactIntegrationRatio
// id is the set the FluidVirtualMass Case Control command selects, frameId the rectangular system of the free surface
// (0 when blank), freeSurfaceZ the intercept of the free surface on its X3 axis (absent when blank: the surface is
// infinitely high), density the density of the fluid, oneSideElemListId and bothSidesElemListId the FluidMassElemList
// cards of the two-dimensional elements wetted on one side and on both sides (0 when blank, not both 0; a
// FluidMassElemList card), planeSymmetry1 and planeSymmetry2 Symmetric, Antisymmetric or NoSymmetry (symmetric,
// antisymmetric, neither). characteristicLength (1.0E10) is the characteristic length and exactIntegrationRatio
// (1.0E-15) the factor of the exact integration distance.
struct FluidVirtualMassCard
{
    base::EntityId id = 0;
    base::EntityId frameId = 0;
    std::optional<double> freeSurfaceZ;
    double density = 0.0;
    base::EntityId oneSideElemListId = 0;
    base::EntityId bothSidesElemListId = 0;
    std::string planeSymmetry1 = "NoSymmetry";
    std::string planeSymmetry2 = "NoSymmetry";
    double characteristicLength = 1.0e10;
    double exactIntegrationRatio = 1.0e-15;
};

} // namespace oor::model
