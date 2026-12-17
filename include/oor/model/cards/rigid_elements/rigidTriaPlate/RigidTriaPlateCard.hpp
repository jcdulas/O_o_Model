#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstdint>

namespace oor::model
{

// One RigidTriaPlate card: a rigid triangular plate.
//
// Record: RigidTriaPlate;id;nodeA;nodeB;nodeC;independentComponentsA;independentComponentsB;independentComponentsC;
//     componentsAtA;componentsAtB;componentsAtC;alphaCoefficient;referenceTemperature
// The first line ends at independentComponentsC (field 8 is blank) and componentsAtA is the first field of the
// continuation line. independentComponents<i> are the independent components at the three grid points,
// dependentComponents<i> the dependent ones, each the digits 1 to 6 as one number (0 when blank: the format gives the
// default 0 of dependentComponents<i>, so the dependent components are taken as written). With independentComponentsA,
// independentComponentsB and independentComponentsC all blank, independentComponentsA is 123456 (the format calls it
// the default), stored resolved. alphaCoefficient is the thermal expansion coefficient (0.0 when blank),
// referenceTemperature the reference temperature (0.0 when blank). The rigid elements share the ID space of the
// elements.
struct RigidTriaPlateCard
{
    base::EntityId id = 0;
    std::array<base::EntityId, 3> nodes{0, 0, 0}; // nodeA, nodeB, nodeC
    std::array<std::int32_t, 3> independent{
        0, 0, 0}; // independentComponentsA, independentComponentsB, independentComponentsC
    std::array<std::int32_t, 3> dependent{0, 0, 0}; // componentsAtA, componentsAtB, componentsAtC
    double alphaCoefficient = 0.0;
    double referenceTemperature = 0.0;
};

} // namespace oor::model
