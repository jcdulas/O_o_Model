#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <cstdint>

namespace oor::model
{

// One RigidBarFromA card: a rigid bar (alternative format): nodeB moves with nodeA in the components componentsB.
//
// Record: RigidBarFromA;id;nodeA;nodeB;componentsB;alphaCoefficient;referenceTemperature
// componentsB are the components at nodeB that move with nodeA, the digits 1 to 6 as one number; a blank componentsB is
// 123456. alphaCoefficient is the thermal expansion coefficient (0.0 when blank), referenceTemperature the reference
// temperature (0.0 when blank). The rigid elements share the ID space of the elements.
struct RigidBarFromACard
{
    base::EntityId id = 0;
    base::EntityId nodeA = 0;
    base::EntityId nodeB = 0;
    std::int32_t componentsB = 123456;
    double alphaCoefficient = 0.0;
    double referenceTemperature = 0.0;
};

} // namespace oor::model
