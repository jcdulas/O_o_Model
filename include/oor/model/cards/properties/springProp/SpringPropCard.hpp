#pragma once

#include "oor/base/ids/EntityId.hpp"

namespace oor::model
{

// One scalar spring property of a SpringProp card.
//
// Record: SpringProp;id1;stiffness1;structuralDamping1;stressCoefficient1;id2;stiffness2;structuralDamping2;
//     stressCoefficient2
//
// A card with two properties gives two SpringPropCard values, each written as a card of its own, so that every property
// can be renumbered or deleted alone (as a RectFrameByNodes with two systems is).
struct SpringPropCard
{
    base::EntityId id = 0;
    double stiffness = 0.0;         // stiffness
    double structuralDamping = 0.0; // damping coefficient
    double stressCoefficient = 0.0; // stress coefficient
};

} // namespace oor::model
