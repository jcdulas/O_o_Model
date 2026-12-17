#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstdint>

namespace oor::model
{

// One RigidTriaPlateFromA card: a rigid triangular plate (alternative format): nodeB and nodeC move with nodeA in the
// components componentsAtB and componentsAtC.
//
// Record: RigidTriaPlateFromA;id;nodeA;nodeB;nodeC;componentsAtB;componentsAtC;alphaCoefficient;referenceTemperature
// componentsAtB and componentsAtC are the components at nodeB and nodeC that move with nodeA, each the digits 1 to 6 as
// one number; a blank one is 123456. alphaCoefficient is the thermal expansion coefficient (0.0 when blank),
// referenceTemperature the reference temperature (0.0 when blank). The rigid elements share the ID space of the
// elements.
struct RigidTriaPlateFromACard
{
    base::EntityId id = 0;
    std::array<base::EntityId, 3> nodes{0, 0, 0};           // nodeA, nodeB, nodeC
    std::array<std::int32_t, 2> components{123456, 123456}; // componentsAtB, componentsAtC
    double alphaCoefficient = 0.0;
    double referenceTemperature = 0.0;
};

} // namespace oor::model
